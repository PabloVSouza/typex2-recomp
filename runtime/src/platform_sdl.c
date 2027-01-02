/* SDL3 standalone platform: window + GL context, audio, input, frame loop.
 * Runs on the host main thread; the guest runs on its own thread.
 *
 * Keys: player 1 WASD, U I O P over J K L ; (the pad's buttons, see keymap_init), 1 start,
 *       5 coin; player 2 the arrows and the numpad, 2 start, 6 coin (X2_KEYS changes them);
 *       F2 = test, F1 = service, F11 = fullscreen, F12 = screenshot,
 *       Esc = quit. Gamepads map to players 1/2 (Back+Start quits).
 * Env: X2_SHOT=<frame> [X2_SHOT_PATH=file.png] saves that frame and exits
 *      if X2_SHOT_EXIT is set (used for automated checks). */
#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <pthread/qos.h>
#endif
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "core.h"
#include "gfx/gfx.h"
#include "gfx/gfx_gl.h"
#include "hle/dsound.h"
#include "jvs.h"
#include "overlay.h"
#include "padmap.h"

static SDL_Window *win;
static SDL_GLContext glc;
/* Metal (gfx/gfx_metal.m): the default on Apple; X2_RENDERER=gl selects GL */
static bool use_metal;
/* Vulkan (gfx/gfx_vk.c): the default on Android; X2_RENDERER=gl selects GL */
static bool use_vk;
#ifdef X2_VULKAN
bool gfx_vk_init(SDL_Window *win, u32 w, u32 h);
u32 gfx_vk_overlay_tex(u32 id, const u8 *rgba, u32 w, u32 h);
void gfx_vk_overlay_quad(float x, float y, float w, float h, u32 tex, int mode, float r, float g, float b, float a);
u32 gfx_vk_run_frames(u32 timeout_ms);
void gfx_vk_present(u32 ww, u32 wh);
void gfx_vk_screenshot(const char *path);
#endif
#ifdef X2_METAL
#include <SDL3/SDL_metal.h>
bool gfx_mtl_init(void *metal_layer, u32 w, u32 h);
bool gfx_mtl_run_frames(u32 timeout_ms);
void gfx_mtl_present(u32 ww, u32 wh);
void gfx_mtl_screenshot(const char *path);
u32 gfx_mtl_overlay_tex(u32 id, const u8 *rgba, u32 w, u32 h);
void gfx_mtl_overlay_quad(float x, float y, float w, float h, u32 tex, int mode, float r, float g, float b, float a);
#endif
static GLuint blit_prog, blit_vao;

static SDL_AudioStream *audio;
static bool fullscreen;

extern bool x2_write_png(const char *path, const u8 *rgba, u32 w, u32 h); /* png.c */

static void screenshot(GLuint tex, u32 w, u32 h, const char *path) {
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    u8 *px = malloc((size_t)w * h * 4);
    glReadPixels(0, 0, (GLsizei)w, (GLsizei)h, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &fbo);
    for (size_t i = 0; i < (size_t)w * h; i++) px[i * 4 + 3] = 255;
    if (x2_write_png(path, px, w, h)) x2_log("screenshot saved to %s", path);
    free(px);
}

/* Presenting needs a drawable from the window server, which macOS does not
 * hand out while the session is locked: a swap would block indefinitely.
 * X2_NOPRESENT=1 forces offscreen-only operation (automated runs). */
#if defined(__APPLE__)
#include <CoreGraphics/CoreGraphics.h>
static bool session_locked(void) {
    CFDictionaryRef d = CGSessionCopyCurrentDictionary();
    if (!d) return true; /* no window-server session at all */
    bool locked = false;
    CFBooleanRef v = CFDictionaryGetValue(d, CFSTR("CGSSessionScreenIsLocked"));
    if (v && CFBooleanGetValue(v)) locked = true;
    CFRelease(d);
    return locked;
}
#else
static bool session_locked(void) { return false; }
#endif
static bool x2_screen_locked(void) {
    static u64 next_check;
    static bool locked;
    if (getenv("X2_NOPRESENT")) return true;
    u64 now = x2_time_ns();
    if (now >= next_check) {
        bool l = session_locked();
        if (l != locked) x2_log("screen %s: %s presentation", l ? "locked" : "unlocked", l ? "pausing" : "resuming");
        locked = l;
        next_check = now + 500000000ull;
    }
    return locked;
}

/* ---- presentation ------------------------------------------------------------ */
static const char *blit_vs =
    "out vec2 uv;\n"
    "void main() {\n"
    "  vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));\n"
    "  uv = vec2(p.x, 1.0 - p.y);\n" /* game images are stored top row first */
    "  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";
static const char *blit_fs =
    "in vec2 uv;\nuniform sampler2D img;\nuniform vec2 rows;\nout vec4 o;\n"
    "void main() { o = vec4(texture(img, vec2(uv.x, rows.x + uv.y * (rows.y - rows.x))).rgb, 1.0); }\n";
static GLint blit_rows; /* texture rows sampled: (0, 1) = whole image */

static GLuint mk_shader(GLenum kind, const char *body) {
    char src[1024];
#ifdef X2_GLES
    snprintf(src, sizeof src, "#version 300 es\nprecision highp float;\n%s", body);
#else
    snprintf(src, sizeof src, "#version 330 core\n%s", body);
#endif
    GLuint s = glCreateShader(kind);
    const char *p = src;
    glShaderSource(s, 1, &p, NULL);
    glCompileShader(s);
    return s;
}

static void blit_init(void) {
    blit_prog = glCreateProgram();
    glAttachShader(blit_prog, mk_shader(GL_VERTEX_SHADER, blit_vs));
    glAttachShader(blit_prog, mk_shader(GL_FRAGMENT_SHADER, blit_fs));
    glLinkProgram(blit_prog);
    glGenVertexArrays(1, &blit_vao);
    blit_rows = glGetUniformLocation(blit_prog, "rows");
    glUseProgram(blit_prog);
    glUniform2f(blit_rows, 0, 1);
}

static void present_image(GLuint tex, u32 tw, u32 th) {
    int ww, wh;
    SDL_GetWindowSizeInPixels(win, &ww, &wh);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glColorMask(1, 1, 1, 1);
    glViewport(0, 0, ww, wh);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    if (!tex || !tw || !th) return;
    /* A 4:3 image with a widescreen picture between bars (KOF XIII Climax's 640x480 mode):
     * show only that band, then letterbox to the game's aspect ratio */
    float v0 = 0, v1 = 1, ih = (float)th;
    if (x2_picture_height((u32)tw, (u32)th) != (u32)th) {
        ih = (float)x2_picture_height((u32)tw, (u32)th);
        v0 = ((float)th - ih) / 2 / (float)th;
        v1 = v0 + ih / (float)th;
    }
    int32_t px, py, vw, vh;
    gfx_present_fit((u32)ww, (u32)wh, (float)tw / ih, &px, &py, &vw, &vh);
    glViewport(px, wh - py - vh, vw, vh); /* GL: y bottom-up */
    glUseProgram(blit_prog);
    glUniform2f(blit_rows, v0, v1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBindSampler(0, 0);
    glBindVertexArray(blit_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3 * 2 - 3);
    glUniform2f(blit_rows, 0, 1); /* the FPS overlay shares the program */
}

/* ---- save states (F5 save, F7 load) ------------------------------------------------
 * One slot per game in the player's data folder, or X2_STATE_PATH. */
static void state_path(char *out, size_t n) {
    if (getenv("X2_STATE_PATH")) {
        snprintf(out, n, "%s", getenv("X2_STATE_PATH"));
        return;
    }
    char *dir = SDL_GetPrefPath("TypeX2", "states");
    snprintf(out, n, "%s%s.state", dir ? dir : "", x2_game && x2_game->id ? x2_game->id : "game");
    SDL_free(dir);
}
static void state_request(bool load) {
    char path[1024];
    state_path(path, sizeof path);
    x2_ss_request(load, path, NULL);
}
/* X2_STATE_AT=s600,l900,...: save (s) or load (l) when the frame count reaches each number */
static const char *state_script;
static void state_script_step(void) {
    if (!state_script) state_script = getenv("X2_STATE_AT") ? getenv("X2_STATE_AT") : "";
    if (!*state_script) return;
    char op = state_script[0];
    unsigned long long at = strtoull(state_script + 1, NULL, 10);
    if (gfx_frame_count() < at) return;
    state_request(op == 'l');
    const char *next = strchr(state_script, ',');
    state_script = next ? next + 1 : "";
}

/* ---- FPS overlay (F10 or X2_FPS=1; overlay.c) ---------------------------------- */
static bool fps_overlay;

/* call once per host loop iteration after the game image is drawn */
static void fps_draw(bool swapped) {
    x2_fps_tick(swapped);
    if (!fps_overlay) return;
    int ww, wh;
    SDL_GetWindowSizeInPixels(win, &ww, &wh);
    x2_fps_draw(ww, wh);
}

/* X2_SHOT_WINDOW=1: screenshots read the window (with overlays) instead of the game image */
static void screenshot_window(const char *path) {
    int ww, wh;
    SDL_GetWindowSizeInPixels(win, &ww, &wh);
    u8 *px = malloc((size_t)ww * wh * 4), *row = malloc((size_t)ww * 4);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, ww, wh, GL_RGBA, GL_UNSIGNED_BYTE, px);
    for (int y = 0; y < wh / 2; y++) { /* GL is bottom-up */
        memcpy(row, px + (size_t)y * ww * 4, (size_t)ww * 4);
        memcpy(px + (size_t)y * ww * 4, px + (size_t)(wh - 1 - y) * ww * 4, (size_t)ww * 4);
        memcpy(px + (size_t)(wh - 1 - y) * ww * 4, row, (size_t)ww * 4);
    }
    for (size_t i = 0; i < (size_t)ww * wh; i++) px[i * 4 + 3] = 255;
    if (x2_write_png(path, px, (u32)ww, (u32)wh)) x2_log("window screenshot saved to %s", path);
    free(px);
    free(row);
}

/* ---- audio -------------------------------------------------------------------- */
static void SDLCALL audio_cb(void *ud, SDL_AudioStream *s, int additional, int total) {
    (void)ud; (void)total;
    static float buf[4096 * 2];
    int frames = additional / (int)(2 * sizeof(float));
    while (frames > 0) {
        int n = frames > 4096 ? 4096 : frames;
        x2_dsound_mix(buf, (u32)n, 48000);
        if (getenv("X2_AUDIOLOG")) {
            static float peak;
            static u32 acc;
            for (int i = 0; i < n * 2; i++) { float v = buf[i] < 0 ? -buf[i] : buf[i]; if (v > peak) peak = v; }
            if ((acc += (u32)n) >= 96000) { x2_log("audio: peak %.3f over the last 2 s", peak); peak = 0; acc = 0; }
        }
        SDL_PutAudioStreamData(s, buf, n * 2 * (int)sizeof(float));
        frames -= n;
    }
}

static int SDLCALL audio_thread(void *ud) {
    (void)ud;
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 2, 48000};
    for (int tries = 0;; tries++) {
        audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audio_cb, NULL);
        if (audio) {
            SDL_ResumeAudioStreamDevice(audio);
            if (tries) x2_log("audio device opened");
            return 0;
        }
        if (!tries) x2_log("audio unavailable (%s); retrying in the background", SDL_GetError());
        SDL_Delay(5000);
    }
}

/* ---- touch controls (overlay.c) ---------------------------------------------------
 * Shown on touch devices while no gamepad is connected; X2_TOUCH=1 forces it on (e.g. to try
 * it with a mouse-less tablet plus a pad), X2_TOUCH=0 off. */
static bool touch_seen;

static bool touch_visible(void) {
    static int force = -2;
    if (force == -2) force = getenv("X2_TOUCH") ? atoi(getenv("X2_TOUCH")) : -1;
    if (force >= 0) return force != 0;
    int n = 0;
    SDL_TouchID *t = SDL_GetTouchDevices(&n);
    SDL_free(t);
    extern bool x2_has_pad0(void);
    return (n > 0 || touch_seen) && !x2_has_pad0();
}

/* An upright screen (a phone, a tablet held upright) with the touch pad: TEST in a strip at the
 * top, the picture under it in the top 60%, the stick and buttons in the rest, side by side, COIN /
 * START at the bottom between them. Sideways, the picture fills the window and the pad lies over it. */
static bool portrait_pad(int ww, int wh) { return ww < wh && touch_visible(); }
static void present_area_update(int ww, int wh) {
    if (portrait_pad(ww, wh)) {
        int top = (int)((float)ww * 0.055f * 2.6f);
        gfx_set_present_area(0, top, ww, (int)((float)wh * 0.6f) - top);
    } else {
        gfx_set_present_area(0, 0, 0, 0);
    }
}

static void touch_event(const SDL_Event *e, int ww, int wh) {
    touch_seen = true;
    if (!touch_visible()) { /* hidden (gamepad in use): release everything */
        x2_touch_release_all();
        return;
    }
    x2_touch_layout(ww, wh, ww < wh);
    int what = e->type == SDL_EVENT_FINGER_DOWN     ? X2_FINGER_DOWN
               : e->type == SDL_EVENT_FINGER_MOTION ? X2_FINGER_MOVE
                                                    : X2_FINGER_UP;
    x2_touch_finger(e->tfinger.fingerID, what, e->tfinger.x * (float)ww, e->tfinger.y * (float)wh);
}

static void touch_draw(int ww, int wh) {
    if (!touch_visible()) return;
    x2_touch_layout(ww, wh, ww < wh);
    x2_touch_draw(ww, wh);
}

/* ---- input ---------------------------------------------------------------------- */
static SDL_Gamepad *pads[2];
/* a player's device when SDL has no gamepad mapping for it (a cabinet encoder, a generic USB stick):
 * read raw, its buttons as b0-b31 (X2_PAD) and its hat or first two axes as the stick */
static SDL_Joystick *joys[2];
bool x2_has_pad0(void) { return pads[0] || joys[0]; }

/* where compiled shaders and pipelines are kept (main.c): Android's app files folder, which is
 * fast internal storage; NULL elsewhere (XDG_CACHE_HOME / ~/.cache). Without it the Android app
 * kept no Vulkan cache and every run compiled as a first play. */
const char *x2_platform_cache_base(void) {
#ifdef __ANDROID__
    return SDL_GetAndroidInternalStoragePath();
#else
    return NULL;
#endif
}

/* x2-player --list-pads (the launcher's controller choice): "pad <name>" per controller SDL sees */
int x2_list_pads(void) {
    if (!SDL_Init(SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    /* some (Bluetooth on macOS) show up after the first events */
    for (Uint64 end = SDL_GetTicks() + 300; SDL_GetTicks() < end;) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n); /* gamepads and raw joysticks, in connection order */
    for (int i = 0; i < n; i++) {
        const char *name = SDL_IsGamepad(ids[i]) ? SDL_GetGamepadNameForID(ids[i]) : SDL_GetJoystickNameForID(ids[i]);
        printf("pad %s\n", name ? name : "Joystick");
    }
    SDL_free(ids);
    fflush(stdout);
    SDL_Quit();
    return 0;
}

/* x2-player --read-input (the launcher's button assignment): a small window asking for a
 * controller button; prints "pad <name>" with the name X2_PAD uses for the first one pressed
 * (south ... r3, back, start, misc, p1-p4; b<n> for a button the device's gamepad mapping leaves
 * out, or any button of a device SDL has no mapping for), nothing when cancelled (Esc, the window
 * closed, 15 s). The d-pad and stick keep their role and are not offered. */
int x2_read_pad_input(void) {
    /* the launcher keeps focus (macOS does not give it to a process started in the background) */
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *w = SDL_CreateWindow("Press a controller button", 460, 110, 0);
    SDL_Renderer *r = w ? SDL_CreateRenderer(w, NULL) : NULL;
    if (w) SDL_RaiseWindow(w);
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n);
    for (int i = 0; i < n; i++)
        if (SDL_IsGamepad(ids[i]))
            SDL_OpenGamepad(ids[i]);
        else
            SDL_OpenJoystick(ids[i]);
    SDL_free(ids);
    const char *got = NULL;
    char raw[8];
    /* a gamepad's raw button press arrives with (or just before) the gamepad event its mapping
     * makes of it: it only counts as b<n> when no gamepad event follows within 100 ms */
    int pending = -1;
    Uint64 pending_at = 0;
    for (Uint64 end = SDL_GetTicks() + 15000; !got && SDL_GetTicks() < end;) {
        SDL_Event e;
        while (!got && SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT || (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE))
                end = 0;
            else if (e.type == SDL_EVENT_JOYSTICK_ADDED) {
                if (SDL_IsGamepad(e.jdevice.which))
                    SDL_OpenGamepad(e.jdevice.which);
                else
                    SDL_OpenJoystick(e.jdevice.which);
            } else if (e.type == SDL_EVENT_JOYSTICK_BUTTON_DOWN && e.jbutton.button < X2P_RAW_COUNT) {
                if (SDL_IsGamepad(e.jbutton.which))
                    pending = e.jbutton.button, pending_at = SDL_GetTicks();
                else
                    x2_padmap_button_name(X2P_RAW + e.jbutton.button, raw), got = raw;
            } else if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
                pending = -1;
                switch (e.gbutton.button) {
                case SDL_GAMEPAD_BUTTON_SOUTH: got = "south"; break;
                case SDL_GAMEPAD_BUTTON_EAST: got = "east"; break;
                case SDL_GAMEPAD_BUTTON_WEST: got = "west"; break;
                case SDL_GAMEPAD_BUTTON_NORTH: got = "north"; break;
                case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: got = "l1"; break;
                case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: got = "r1"; break;
                case SDL_GAMEPAD_BUTTON_LEFT_STICK: got = "l3"; break;
                case SDL_GAMEPAD_BUTTON_RIGHT_STICK: got = "r3"; break;
                case SDL_GAMEPAD_BUTTON_BACK: got = "back"; break;
                case SDL_GAMEPAD_BUTTON_START: got = "start"; break;
                case SDL_GAMEPAD_BUTTON_MISC1: got = "misc"; break;
                case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: got = "p1"; break;
                case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: got = "p3"; break;
                case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: got = "p2"; break;
                case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: got = "p4"; break;
                default: break; /* the d-pad, Guide */
                }
            } else if (e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && e.gaxis.value > 16000) {
                if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER) got = "l2";
                if (e.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) got = "r2";
                if (got) pending = -1;
            }
        }
        if (!got && pending >= 0 && SDL_GetTicks() - pending_at > 100)
            x2_padmap_button_name(X2P_RAW + pending, raw), got = raw;
        if (r) {
            SDL_SetRenderDrawColor(r, 27, 30, 62, 255);
            SDL_RenderClear(r);
            SDL_SetRenderDrawColor(r, 60, 220, 255, 255);
            SDL_RenderDebugText(r, 20, 34, "Press a button on your controller");
            SDL_SetRenderDrawColor(r, 150, 150, 180, 255);
            SDL_RenderDebugText(r, 20, 62, "(Esc or close this window to cancel)");
            SDL_RenderPresent(r);
        }
        SDL_Delay(10);
    }
    if (got) printf("pad %s\n", got);
    fflush(stdout);
    SDL_Quit();
    return 0;
}

/* SDL's gamepad button for each named padmap button (X2P_SOUTH ... X2P_PADDLE4; the triggers are axes) */
static const SDL_GamepadButton pad_button[X2P_RAW] = {
    SDL_GAMEPAD_BUTTON_SOUTH,        SDL_GAMEPAD_BUTTON_EAST,          SDL_GAMEPAD_BUTTON_WEST,
    SDL_GAMEPAD_BUTTON_NORTH,        SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    SDL_GAMEPAD_BUTTON_INVALID,      SDL_GAMEPAD_BUTTON_INVALID,       SDL_GAMEPAD_BUTTON_LEFT_STICK,
    SDL_GAMEPAD_BUTTON_RIGHT_STICK,  SDL_GAMEPAD_BUTTON_BACK,          SDL_GAMEPAD_BUTTON_START,
    SDL_GAMEPAD_BUTTON_MISC1,        SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1, SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2,
    SDL_GAMEPAD_BUTTON_LEFT_PADDLE1, SDL_GAMEPAD_BUTTON_LEFT_PADDLE2,
};

/* a player's controller as cabinet bits (X2_PAD_COIN for coin, X2_PAD_TEST for Test): a gamepad's
 * buttons by name, plus any raw buttons X2_PAD maps (b0-b31); a raw joystick's buttons, hat and
 * first two axes */
static u16 pad_bits(int player) {
    SDL_Gamepad *g = pads[player];
    SDL_Joystick *j = g ? SDL_GetGamepadJoystick(g) : joys[player];
    if (!j) return 0;
    u16 v = 0;
    const int dead = 16000, trig = 16000;
    bool down[X2P_COUNT] = {0};
    if (g) {
        s16 lx = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX), ly = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY);
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_UP) || ly < -dead) v |= JVS_UP;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || ly > dead) v |= JVS_DOWN;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || lx < -dead) v |= JVS_LEFT;
        if (SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || lx > dead) v |= JVS_RIGHT;
        for (int i = 0; i < X2P_RAW; i++)
            if (pad_button[i] != SDL_GAMEPAD_BUTTON_INVALID) down[i] = SDL_GetGamepadButton(g, pad_button[i]);
        down[X2P_L2] = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > trig;
        down[X2P_R2] = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > trig;
    } else { /* raw: the first hat, else the first two axes, as the stick */
        Uint8 hat = SDL_GetNumJoystickHats(j) > 0 ? SDL_GetJoystickHat(j, 0) : 0;
        int na = SDL_GetNumJoystickAxes(j);
        s16 lx = na > 0 ? SDL_GetJoystickAxis(j, 0) : 0, ly = na > 1 ? SDL_GetJoystickAxis(j, 1) : 0;
        if ((hat & SDL_HAT_UP) || ly < -dead) v |= JVS_UP;
        if ((hat & SDL_HAT_DOWN) || ly > dead) v |= JVS_DOWN;
        if ((hat & SDL_HAT_LEFT) || lx < -dead) v |= JVS_LEFT;
        if ((hat & SDL_HAT_RIGHT) || lx > dead) v |= JVS_RIGHT;
    }
    /* buttons per padmap.h (the game's default, or X2_PAD / X2_PAD2) */
    const u16 *map = x2_padmap_player(player);
    int nb = SDL_GetNumJoystickButtons(j);
    for (int i = 0; i < X2P_RAW_COUNT && i < nb; i++)
        if (!g || map[X2P_RAW + i])
            down[X2P_RAW + i] = SDL_GetJoystickButton(j, i); /* a gamepad's: only those mapped */
    for (int i = 0; i < X2P_COUNT; i++)
        if (down[i]) v |= map[i];
    /* X2_PADLOG=1: each change of the controller buttons SDL reports, and what they press (as the
     * RetroArch core's X2_PADLOG; tells a layout problem from a controller naming one) */
    static int padlog = -1;
    if (padlog < 0) padlog = getenv("X2_PADLOG") != NULL;
    if (padlog) {
        char s[256] = "", nm[8];
        for (int i = 0; i < X2P_COUNT; i++)
            if (down[i]) {
                x2_padmap_button_name(i, nm);
                snprintf(s + strlen(s), sizeof s - strlen(s), " %s", nm);
            }
        static char last[2][256];
        if (strcmp(s, last[player])) {
            char lab[16];
            x2_padmap_label(v & ~(JVS_UP | JVS_DOWN | JVS_LEFT | JVS_RIGHT), lab);
            x2_log("pad %d: %s (%s) -> %s", player + 1, s[0] ? s + 1 : "-",
                   g ? SDL_GetGamepadName(g) : SDL_GetJoystickName(j), lab);
            snprintf(last[player], sizeof last[player], "%s", s);
        }
    }
    return v;
}

/* ---- keyboard map -----------------------------------------------------------------
 * Each player's keys stand for a gamepad: the directions, start, coin and the pad's ten
 * buttons, which then press what the game's pad layout says (X2_PAD, padmap.h), so the
 * keyboard follows the same layout as a controller. Keys are named by position as browsers
 * name them (KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), the same on
 * any keyboard layout. X2_KEYS=1west=KeyU,2start=Digit2,1l2=-,... changes single entries;
 * actions: up down left right start coin and south east west north l1 r1 l2 r2 l3 r3,
 * after the player (1 or 2); "-" unbinds. */
enum { KA_UP, KA_DOWN, KA_LEFT, KA_RIGHT, KA_START, KA_COIN, KA_PAD, KA_COUNT = KA_PAD + X2P_PAD10 };
static const char *const ka_names[KA_COUNT] = {"up",   "down",  "left", "right", "start", "coin", "south", "east",
                                               "west", "north", "l1",   "r1",    "l2",    "r2",   "l3",    "r3"};
static SDL_Scancode keymap[2][KA_COUNT];

static SDL_Scancode key_code(const char *s) {
    static const struct {
        const char *name;
        SDL_Scancode sc;
    } named[] = {
        {"ArrowUp", SDL_SCANCODE_UP},
        {"ArrowDown", SDL_SCANCODE_DOWN},
        {"ArrowLeft", SDL_SCANCODE_LEFT},
        {"ArrowRight", SDL_SCANCODE_RIGHT},
        {"Space", SDL_SCANCODE_SPACE},
        {"Enter", SDL_SCANCODE_RETURN},
        {"Tab", SDL_SCANCODE_TAB},
        {"Backspace", SDL_SCANCODE_BACKSPACE},
        {"ShiftLeft", SDL_SCANCODE_LSHIFT},
        {"ShiftRight", SDL_SCANCODE_RSHIFT},
        {"ControlLeft", SDL_SCANCODE_LCTRL},
        {"ControlRight", SDL_SCANCODE_RCTRL},
        {"AltLeft", SDL_SCANCODE_LALT},
        {"AltRight", SDL_SCANCODE_RALT},
        {"MetaLeft", SDL_SCANCODE_LGUI},
        {"MetaRight", SDL_SCANCODE_RGUI},
        {"CapsLock", SDL_SCANCODE_CAPSLOCK},
        {"Minus", SDL_SCANCODE_MINUS},
        {"Equal", SDL_SCANCODE_EQUALS},
        {"BracketLeft", SDL_SCANCODE_LEFTBRACKET},
        {"BracketRight", SDL_SCANCODE_RIGHTBRACKET},
        {"Backslash", SDL_SCANCODE_BACKSLASH},
        {"IntlBackslash", SDL_SCANCODE_NONUSBACKSLASH},
        {"Semicolon", SDL_SCANCODE_SEMICOLON},
        {"Quote", SDL_SCANCODE_APOSTROPHE},
        {"Backquote", SDL_SCANCODE_GRAVE},
        {"Comma", SDL_SCANCODE_COMMA},
        {"Period", SDL_SCANCODE_PERIOD},
        {"Slash", SDL_SCANCODE_SLASH},
        {"Insert", SDL_SCANCODE_INSERT},
        {"Delete", SDL_SCANCODE_DELETE},
        {"Home", SDL_SCANCODE_HOME},
        {"End", SDL_SCANCODE_END},
        {"PageUp", SDL_SCANCODE_PAGEUP},
        {"PageDown", SDL_SCANCODE_PAGEDOWN},
        {"NumpadAdd", SDL_SCANCODE_KP_PLUS},
        {"NumpadSubtract", SDL_SCANCODE_KP_MINUS},
        {"NumpadMultiply", SDL_SCANCODE_KP_MULTIPLY},
        {"NumpadDivide", SDL_SCANCODE_KP_DIVIDE},
        {"NumpadEnter", SDL_SCANCODE_KP_ENTER},
        {"NumpadDecimal", SDL_SCANCODE_KP_PERIOD},
    };
    if (!strncmp(s, "Key", 3) && s[3] >= 'A' && s[3] <= 'Z' && !s[4]) return SDL_SCANCODE_A + (s[3] - 'A');
    if (!strncmp(s, "Digit", 5) && s[5] >= '0' && s[5] <= '9' && !s[6])
        return s[5] == '0' ? SDL_SCANCODE_0 : SDL_SCANCODE_1 + (s[5] - '1');
    if (!strncmp(s, "Numpad", 6) && s[6] >= '0' && s[6] <= '9' && !s[7])
        return s[6] == '0' ? SDL_SCANCODE_KP_0 : SDL_SCANCODE_KP_1 + (s[6] - '1');
    for (size_t i = 0; i < sizeof named / sizeof named[0]; i++)
        if (!strcmp(s, named[i].name)) return named[i].sc;
    return SDL_SCANCODE_UNKNOWN;
}

static void keymap_init(void) {
    /* player 1 on the left: WASD, buttons U I O P over J K L ; (west north r1 l1 over south east r2 l2, as
     * an 8-button stick's rows); player 2 on the right: the arrows and the numpad's 7 8 9 - over 4 5 6 + */
    static const char *const def[2][KA_COUNT] = {
        {"KeyW", "KeyS", "KeyA", "KeyD", "Digit1", "Digit5", "KeyJ", "KeyK", "KeyU", "KeyI", "KeyP", "KeyO",
         "Semicolon", "KeyL", "-", "-"},
        {"ArrowUp", "ArrowDown", "ArrowLeft", "ArrowRight", "Digit2", "Digit6", "Numpad4", "Numpad5", "Numpad7",
         "Numpad8", "NumpadSubtract", "Numpad9", "NumpadAdd", "Numpad6", "-", "-"},
    };
    for (int p = 0; p < 2; p++)
        for (int a = 0; a < KA_COUNT; a++) keymap[p][a] = key_code(def[p][a]);
    const char *e = getenv("X2_KEYS");
    if (!e) return;
    char buf[1024];
    snprintf(buf, sizeof buf, "%s", e);
    for (char *save = NULL, *tok = strtok_r(buf, ", ", &save); tok; tok = strtok_r(NULL, ", ", &save)) {
        char *eq = strchr(tok, '=');
        int p = tok[0] - '1', a = -1;
        if (eq) {
            *eq = 0;
            for (int i = 0; i < KA_COUNT; i++)
                if (!strcmp(tok + 1, ka_names[i])) a = i;
        }
        if (!eq || p < 0 || p > 1 || a < 0) {
            x2_log("X2_KEYS: unknown entry '%s'", tok);
            continue;
        }
        keymap[p][a] = key_code(eq + 1);
        if (keymap[p][a] == SDL_SCANCODE_UNKNOWN && strcmp(eq + 1, "-")) x2_log("X2_KEYS: unknown key '%s'", eq + 1);
    }
}

/* a player's keys as cabinet bits; *coin set while their coin key is down */
static u16 key_bits(const bool *k, int p, bool *coin) {
    static const u16 dirs[KA_PAD] = {JVS_UP, JVS_DOWN, JVS_LEFT, JVS_RIGHT, JVS_START, 0};
    const u16 *map = x2_padmap_player(p);
    u16 v = 0;
    for (int a = 0; a < KA_COUNT; a++) {
        SDL_Scancode sc = keymap[p][a];
        if (sc == SDL_SCANCODE_UNKNOWN || !k[sc]) continue;
        if (a == KA_COIN)
            *coin = true;
        else
            v |= a < KA_PAD ? dirs[a] : map[a - KA_PAD];
    }
    return v;
}

static void update_inputs(void) {
    const bool *k = SDL_GetKeyboardState(NULL);
    static bool keys_ready;
    if (!keys_ready) {
        keymap_init();
        keys_ready = true;
    }
    bool kcoin1 = false, kcoin2 = false;
    u16 p1 = key_bits(k, 0, &kcoin1), p2 = key_bits(k, 1, &kcoin2);
    if (k[SDL_SCANCODE_F1]) p1 |= JVS_SERVICE;
    u16 pad1 = pad_bits(0), pad2 = pad_bits(1);
    p1 |= pad1;
    p2 |= pad2;
    u16 touch_bits;
    bool touch_coin, touch_test;
    x2_touch_state(&touch_bits, &touch_coin, &touch_test);
    p1 |= touch_bits;
    /* coin: a key, the touch pad, or a button mapped to it (Back by default, X2_PAD k) */
    bool coin1 = kcoin1 || touch_coin || (p1 & X2_PAD_COIN), coin2 = kcoin2 || (p2 & X2_PAD_COIN);
    /* Test from the pad: a button mapped to it (X2_PAD), or the controller's coin button held down */
    bool pad_test = ((p1 | p2) & X2_PAD_TEST) != 0;
    pad_test |= x2_padmap_hold_test(0, (pad1 & X2_PAD_COIN) != 0);
    pad_test |= x2_padmap_hold_test(1, (pad2 & X2_PAD_COIN) != 0);
    p1 &= (u16) ~(X2_PAD_TEST | X2_PAD_COIN);
    p2 &= (u16) ~(X2_PAD_TEST | X2_PAD_COIN);
    bool script_test = x2_script_input(gfx_frame_count(), &p1, &coin1, &p2, &coin2); /* X2_INPUT, see padmap.h */
    jvs_set_inputs(k[SDL_SCANCODE_F2] || script_test || touch_test || pad_test ? JVS_SYS_TEST : 0, p1, p2, coin1, coin2);
}

/* a controller name the launcher wrote (X2_PLAYER1 / 2) against SDL's: case ignored, either one
 * containing the other (the Gamepad API and SDL spell some names a little differently) */
static bool pad_name_matches(const char *want, const char *name) {
    if (!want || !name || !*want || !*name) return false;
    char a[128], b[128];
    size_t i = 0;
    for (; want[i] && i < sizeof a - 1; i++) a[i] = (char)SDL_tolower((unsigned char)want[i]);
    a[i] = 0;
    for (i = 0; name[i] && i < sizeof b - 1; i++) b[i] = (char)SDL_tolower((unsigned char)name[i]);
    b[i] = 0;
    return strstr(a, b) || strstr(b, a);
}

/* a device's name: its gamepad name when SDL has a mapping for it, else the joystick's */
static const char *device_name(SDL_JoystickID id) {
    const char *n = SDL_IsGamepad(id) ? SDL_GetGamepadNameForID(id) : SDL_GetJoystickNameForID(id);
    return n ? n : "Joystick";
}

/* each player's controller: X2_PLAYER1 / X2_PLAYER2 name one ("keyboard": none, the player uses
 * the keyboard); the others, and a named one not connected, go in connection order, gamepads
 * before raw joysticks (devices SDL has no mapping for: arcade encoders, generic USB sticks) */
static void open_pads(void) {
    int n = 0;
    SDL_JoystickID *ids = SDL_GetJoysticks(&n);
    const char *want[2] = {getenv("X2_PLAYER1"), getenv("X2_PLAYER2")};
    bool used[16] = {0}, keyboard[2] = {0};
    int pick[2] = {-1, -1};
    if (n > 16) n = 16;
    for (int p = 0; p < 2; p++) {
        if (!want[p] || !*want[p]) continue;
        if (!SDL_strcasecmp(want[p], "keyboard")) {
            keyboard[p] = true;
            continue;
        }
        for (int i = 0; i < n && pick[p] < 0; i++)
            if (!used[i] && pad_name_matches(want[p], device_name(ids[i]))) pick[p] = i, used[i] = true;
        if (pick[p] < 0) x2_log("X2_PLAYER%d: no controller \"%s\" connected", p + 1, want[p]);
    }
    for (int pass = 0; pass < 2; pass++) /* gamepads, then raw joysticks */
        for (int p = 0; p < 2; p++)
            for (int i = 0; i < n && pick[p] < 0 && !keyboard[p]; i++)
                if (!used[i] && SDL_IsGamepad(ids[i]) == (pass == 0)) pick[p] = i, used[i] = true;
    for (int i = 0; i < 2; i++) {
        if (pads[i]) { SDL_CloseGamepad(pads[i]); pads[i] = NULL; }
        if (joys[i]) {
            SDL_CloseJoystick(joys[i]);
            joys[i] = NULL;
        }
        if (pick[i] < 0) continue;
        SDL_JoystickID id = ids[pick[i]];
        if (SDL_IsGamepad(id)) {
            pads[i] = SDL_OpenGamepad(id);
            if (pads[i]) {
                char *m = SDL_GetGamepadMapping(pads[i]);
                x2_log("pad %d: %s (%s)", i, SDL_GetGamepadName(pads[i]), m ? m : "no mapping");
                SDL_free(m);
            }
        } else if ((joys[i] = SDL_OpenJoystick(id)) != NULL) {
            if (SDL_GetNumJoystickButtons(joys[i]) == 0) { /* a sensor or a wheel axis, not a controller */
                SDL_CloseJoystick(joys[i]);
                joys[i] = NULL;
                continue;
            }
            x2_log("pad %d: %s (no gamepad mapping: raw, %d buttons as b0-b%d, %d hats, %d axes)", i,
                   SDL_GetJoystickName(joys[i]), SDL_GetNumJoystickButtons(joys[i]),
                   SDL_GetNumJoystickButtons(joys[i]) - 1, SDL_GetNumJoystickHats(joys[i]),
                   SDL_GetNumJoystickAxes(joys[i]));
        }
    }
    SDL_free(ids);
}

/* ---- main loop ------------------------------------------------------------------- */
void x2_discord_start(void); /* discord.c: the game on the player's Discord profile (desktop) */

int x2_platform_run(X2Thread *guest, bool start_fullscreen) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) x2_fatal("SDL_Init: %s", SDL_GetError());
#ifndef __ANDROID__
    x2_discord_start();
#endif
#ifdef X2_GLES
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#endif
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    fullscreen = start_fullscreen;
#ifdef X2_METAL
    use_metal = !(getenv("X2_RENDERER") && !strcmp(getenv("X2_RENDERER"), "gl"));
#endif
#ifdef X2_VULKAN
    use_vk = !(getenv("X2_RENDERER") && !strcmp(getenv("X2_RENDERER"), "gl"));
#endif
    /* The window starts windowed and hidden when it goes full screen: full screen comes after the
     * renderer and the display mode are set up, as F11 does it. Created full screen, the window took
     * the desktop's size and then the display mode switch (X2_DISPLAY_MODE: a CRT at 640x480 on
     * Windows) flickered and left the picture too large until F11 was pressed twice (#19). */
    int win_w = 1280, win_h = 720;
    SDL_Rect usable;
    if (SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &usable) && usable.w > 0 && usable.h > 0 &&
        (usable.w < win_w || usable.h < win_h)) { /* a small desktop: a 16:9 window that fits */
        win_w = usable.w * 9 / 10;
        win_h = win_w * 9 / 16;
        if (win_h > usable.h * 9 / 10) {
            win_h = usable.h * 9 / 10;
            win_w = win_h * 16 / 9;
        }
    }
    /* the game in the title bar and the task bar: "<game> - Type X2 recomp" */
    char title[192] = "Type X2 recomp";
    const char *game_name = x2_game && x2_game->title ? x2_game->title : x2_game ? x2_game->id : NULL;
    if (game_name) snprintf(title, sizeof title, "%s - Type X2 recomp", game_name);
    win = SDL_CreateWindow(title, win_w, win_h,
                           (use_metal ? SDL_WINDOW_METAL
                            : use_vk  ? SDL_WINDOW_VULKAN
                                      : SDL_WINDOW_OPENGL) |
                               SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                               (fullscreen || getenv("X2_NOPRESENT") ? SDL_WINDOW_HIDDEN : 0));
    if (!win) x2_fatal("SDL_CreateWindow: %s", SDL_GetError());
#ifdef X2_METAL
    if (use_metal) {
        SDL_MetalView view = SDL_Metal_CreateView(win);
        if (!view || !gfx_mtl_init(SDL_Metal_GetLayer(view), 1280, 720)) { /* no Metal: GL in a new window */
            x2_log("metal unavailable; using OpenGL");
            use_metal = false;
            if (view) SDL_Metal_DestroyView(view);
            SDL_WindowFlags fl = SDL_GetWindowFlags(win);
            SDL_DestroyWindow(win);
            win = SDL_CreateWindow(title, win_w, win_h, (fl & ~SDL_WINDOW_METAL) | SDL_WINDOW_OPENGL);
            if (!win) x2_fatal("SDL_CreateWindow: %s", SDL_GetError());
        }
    }
#endif
#ifdef X2_VULKAN
    if (use_vk && !gfx_vk_init(win, 1280, 720)) { /* no Vulkan 1.3: GL in a new window */
        x2_log("vulkan unavailable; using OpenGL");
        use_vk = false;
        SDL_WindowFlags fl = SDL_GetWindowFlags(win);
        SDL_DestroyWindow(win);
        win = SDL_CreateWindow(title, win_w, win_h, (fl & ~SDL_WINDOW_VULKAN) | SDL_WINDOW_OPENGL);
        if (!win) x2_fatal("SDL_CreateWindow: %s", SDL_GetError());
    }
#endif
    if (!use_metal && !use_vk) {
        glc = SDL_GL_CreateContext(win);
        if (!glc) x2_fatal("SDL_GL_CreateContext: %s", SDL_GetError());
        SDL_GL_MakeCurrent(win, glc);
#ifdef _WIN32
        x2_gl_load((void *(*)(const char *))SDL_GL_GetProcAddress);
#endif
        /* The guest paces itself to 60 Hz; a vsynced swap can block forever when the
         * screen is locked or the display sleeps, so vsync is opt-in (X2_VSYNC=1). */
        SDL_GL_SetSwapInterval(getenv("X2_VSYNC") ? 1 : 0);
        x2_log("GL %s / %s", glGetString(GL_VERSION), glGetString(GL_RENDERER));
        gfx_gl_init(1280, 720);
        blit_init();
    }
    x2_ov_api(use_metal ? X2_OV_METAL : use_vk ? X2_OV_VULKAN : X2_OV_GL);
    SDL_HideCursor();
    /* X2_DISPLAY_MODE=640x480[@60]: full screen switches the display to that mode (a CRT at the
     * game's resolution) instead of using the desktop's */
    const char *dm = getenv("X2_DISPLAY_MODE");
    int dw = 0, dh = 0;
    float dhz = 0;
    if (dm && sscanf(dm, "%dx%d@%f", &dw, &dh, &dhz) >= 2 && dw > 0 && dh > 0) {
        SDL_DisplayMode mode;
        if (SDL_GetClosestFullscreenDisplayMode(SDL_GetDisplayForWindow(win), dw, dh, dhz, false, &mode) &&
            SDL_SetWindowFullscreenMode(win, &mode))
            x2_log("full screen in display mode %dx%d@%.0f", mode.w, mode.h, mode.refresh_rate);
        else
            x2_log("no display mode near %s: %s", dm, SDL_GetError());
    }
#ifdef _WIN32
    /* OpenGL on Windows: full screen at the desktop's mode is exclusive, not a borderless window
     * covering the screen. Older AMD drivers flicker with the latter (a Radeon HD 7800 on a CRT,
     * #19) and are fine with the former; same resolution, so nothing visible changes.
     * X2_EXCLUSIVE=0 keeps the borderless window. */
    const char *ex = getenv("X2_EXCLUSIVE");
    if (!use_metal && !use_vk && !(dm && dw > 0 && dh > 0) && !(ex && !strcmp(ex, "0"))) {
        const SDL_DisplayMode *desk = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(win));
        if (desk && SDL_SetWindowFullscreenMode(win, desk))
            x2_log("full screen exclusive at the desktop's mode %dx%d@%.0f", desk->w, desk->h, desk->refresh_rate);
    }
#endif
    if (fullscreen) {
        SDL_SetWindowFullscreen(win, true);
        if (!getenv("X2_NOPRESENT")) SDL_ShowWindow(win);
        SDL_SyncWindow(win);
    }

    /* audio is opened (and retried) off the main loop: CoreAudio calls can
     * block for a long time, e.g. while the session is locked */
    SDL_Thread *at = SDL_CreateThread(audio_thread, "x2-audio-open", NULL);
    SDL_DetachThread(at);
    open_pads();

    const char *shot_env = getenv("X2_SHOT");
    u64 shot_frame = shot_env ? strtoull(shot_env, NULL, 10) : 0;
    const char *shot_path = getenv("X2_SHOT_PATH") ? getenv("X2_SHOT_PATH") : "x2_shot.png";
    bool want_shot = false;
    GLuint tex = 0;
    u32 tw = 0, th = 0;
    bool running = true;
    x2_thread_perf("x2-render", true); /* renderer stays on performance cores */
    fps_overlay = getenv("X2_FPS") && *getenv("X2_FPS") != '0';
    char win_shot[1024] = "";
    x2_log("platform: entering main loop");
    u64 loops = 0;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
            else if (e.type == SDL_EVENT_KEY_DOWN) {
                if (e.key.scancode == SDL_SCANCODE_ESCAPE || e.key.scancode == SDL_SCANCODE_AC_BACK)
                    running = false; /* Esc, or Android back (button / gesture) */
                if (e.key.scancode == SDL_SCANCODE_F11) {
                    fullscreen = !fullscreen;
                    SDL_SetWindowFullscreen(win, fullscreen);
                }
                if (e.key.scancode == SDL_SCANCODE_F12) want_shot = true;
                if (e.key.scancode == SDL_SCANCODE_F10) fps_overlay = !fps_overlay;
                if (e.key.scancode == SDL_SCANCODE_F5 || e.key.scancode == SDL_SCANCODE_F7)
                    state_request(e.key.scancode == SDL_SCANCODE_F7);
                if (e.key.scancode == SDL_SCANCODE_F9) { /* capture: draw log of the next frame + window screenshot */
                    static int ncap;
                    gfx_request_capture();
                    snprintf(win_shot, sizeof win_shot, "x2_capture-%d.png", ++ncap);
                    x2_log("F9: capture %d", ncap);
                }
            } else if (e.type == SDL_EVENT_GAMEPAD_ADDED || e.type == SDL_EVENT_GAMEPAD_REMOVED ||
                       e.type == SDL_EVENT_JOYSTICK_ADDED || e.type == SDL_EVENT_JOYSTICK_REMOVED) {
                open_pads();
            } else if (e.type == SDL_EVENT_FINGER_DOWN || e.type == SDL_EVENT_FINGER_MOTION ||
                       e.type == SDL_EVENT_FINGER_UP || e.type == SDL_EVENT_FINGER_CANCELED) {
                int ww, wh;
                SDL_GetWindowSizeInPixels(win, &ww, &wh);
                touch_event(&e, ww, wh);
            }
        }
        for (int i = 0; i < 2; i++)
            if (pads[i] && SDL_GetGamepadButton(pads[i], SDL_GAMEPAD_BUTTON_BACK) &&
                SDL_GetGamepadButton(pads[i], SDL_GAMEPAD_BUTTON_START))
                running = false; /* frontend-friendly exit (ES-DE) */
        if (getenv("X2_HEARTBEAT") && (++loops % 120 == 1 || loops < 4)) x2_log("platform: loop %llu, frames %llu", (unsigned long long)loops, (unsigned long long)gfx_frame_count());
        update_inputs();
        state_script_step();
        GLuint t;
        u32 w, h;
        if (loops < 4 && getenv("X2_HEARTBEAT")) x2_log("platform: run_frames");
        bool fresh;
#ifdef X2_METAL
        if (use_metal)
            fresh = gfx_mtl_run_frames(20);
        else
#endif
#ifdef X2_VULKAN
            if (use_vk)
            fresh = gfx_vk_run_frames(20);
        else
#endif
            fresh = gfx_gl_run_frames(20, &t, &w, &h);
        if (fresh) {
            if (!use_metal && !use_vk) {
                tex = t;
                tw = w;
                th = h;
            }
            /* X2_SHOT=f1,f2,...: save each listed frame (path gets -<frame> before .png) */
            if (shot_frame && gfx_frame_count() >= shot_frame) {
                char path[1024];
                const char *dot = strrchr(shot_path, '.');
                if (strchr(shot_env, ',') && dot)
                    snprintf(path, sizeof path, "%.*s-%llu%s", (int)(dot - shot_path), shot_path,
                             (unsigned long long)shot_frame, dot);
                else
                    snprintf(path, sizeof path, "%s", shot_path);
#ifdef X2_METAL
                if (use_metal)
                    gfx_mtl_screenshot(path);
                else
#endif
#ifdef X2_VULKAN
                    if (use_vk)
                    gfx_vk_screenshot(path);
                else
#endif
                    if (getenv("X2_SHOT_WINDOW"))
                    snprintf(win_shot, sizeof win_shot, "%s", path);
                else screenshot(tex, tw, th, path);
                const char *next = strchr(shot_env, ',');
                shot_frame = 0;
                if (next) {
                    shot_env = next + 1;
                    shot_frame = strtoull(shot_env, NULL, 10);
                }
                if (!shot_frame && getenv("X2_SHOT_EXIT")) running = false;
            }
        }
        if (want_shot) {
#ifdef X2_METAL
            if (use_metal)
                gfx_mtl_screenshot(shot_path);
            else
#endif
#ifdef X2_VULKAN
                if (use_vk)
                gfx_vk_screenshot(shot_path);
            else
#endif
                screenshot(tex, tw, th, shot_path);
            want_shot = false;
        }
        /* Never let presentation stall the game: skip it while the window is
         * not visible (locked screen, minimized), and drop vsync if a swap
         * blocks (display asleep / no vblank), restoring it after a while. */
        SDL_WindowFlags wf = SDL_GetWindowFlags(win);
        {
            int pw, ph;
            SDL_GetWindowSizeInPixels(win, &pw, &ph);
            present_area_update(pw, ph);
        }
        if ((wf & (SDL_WINDOW_OCCLUDED | SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED)) || x2_screen_locked()) {
            SDL_Delay(2);
        } else if (use_metal) {
#ifdef X2_METAL
            int ww, wh;
            SDL_GetWindowSizeInPixels(win, &ww, &wh);
            fps_draw(true); /* overlays: queued, drawn by the present */
            touch_draw(ww, wh);
            gfx_mtl_present((u32)ww, (u32)wh);
#endif
        } else if (use_vk) {
#ifdef X2_VULKAN
            int ww, wh;
            SDL_GetWindowSizeInPixels(win, &ww, &wh);
            fps_draw(true); /* overlays: queued, drawn by the present */
            touch_draw(ww, wh);
            gfx_vk_present((u32)ww, (u32)wh);
#endif
        } else {
            present_image(tex, tw, th);
            fps_draw(true);
            {
                int ww, wh;
                SDL_GetWindowSizeInPixels(win, &ww, &wh);
                touch_draw(ww, wh);
            }
            extern void gfx_gl_unbind_textures(void);
            gfx_gl_unbind_textures(); /* the blit bound the game's backbuffer texture */
            if (win_shot[0]) {
                screenshot_window(win_shot);
                win_shot[0] = 0;
            }
            u64 t0 = x2_time_ns();
            SDL_GL_SwapWindow(win);
            u64 dt = x2_time_ns() - t0;
            /* A stalled swap turns vsync off; X2_VSYNC tries it again 10 s later (a locked screen or a
             * sleeping display stalls swaps for a while). Stalling again within 5 s of that means the
             * driver can't keep it: each switch flashed a full screen GL window on Windows (#19), so
             * it stays off for the session. */
            static bool vsync_off, vsync_given_up;
            static u64 vsync_off_at, vsync_on_at;
            if (!vsync_off && dt > 100000000ull) {
                vsync_given_up = vsync_on_at && x2_time_ns() - vsync_on_at < 5000000000ull;
                x2_log("swap took %llu ms; disabling vsync%s", (unsigned long long)(dt / 1000000ull),
                       vsync_given_up ? " for this session (it stalled again when turned back on)" : "");
                SDL_GL_SetSwapInterval(0);
                vsync_off = true;
                vsync_off_at = x2_time_ns();
            } else if (vsync_off && !vsync_given_up && getenv("X2_VSYNC") &&
                       x2_time_ns() - vsync_off_at > 10000000000ull) {
                SDL_GL_SetSwapInterval(1);
                vsync_off = false;
                vsync_on_at = x2_time_ns();
            }
            if (vsync_off) SDL_Delay(1);
        }
        if (loops < 4 && getenv("X2_HEARTBEAT")) x2_log("platform: presented");
        if (guest->finished) running = false;
    }
    x2_exit_process(0);
}
