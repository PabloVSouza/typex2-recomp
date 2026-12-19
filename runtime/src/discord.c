/* Discord Rich Presence for the standalone player: "Playing Type X2 Recomp", the game's title and
 * the time since it started, on the profile of a player running the Discord desktop app.
 *
 * Discord's local IPC, without its SDK (proprietary): a Unix socket discord-ipc-<0..9> in the
 * runtime / temp folder (Linux also Flatpak and Snap ones), a named pipe \\.\pipe\discord-ipc-<n>
 * on Windows. Each frame is an opcode and a length (u32, little-endian) and that much JSON:
 * opcode 0 the handshake with the application's id, 1 a command (SET_ACTIVITY). Discord clears
 * the activity when the connection closes, so the process ending is enough. Without Discord
 * nothing happens: the thread tries again every 20 s. X2_DISCORD=0 turns it off. Desktop only
 * (CMake): Discord's phone app takes no presence from other apps. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <SDL3/SDL.h>

#include "core.h"

#ifdef _WIN32
#include <process.h>
#define getpid _getpid
#else
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#endif

/* the "Type X2 Recomp" application in Discord's developer portal; its art asset "icon" is the
 * launcher's icon */
#define DISCORD_APP_ID "1583988287347888211"

typedef struct {
#ifdef _WIN32
    void *pipe;
#else
    int fd;
#endif
} Ipc;

static bool ipc_open(Ipc *c) {
#ifdef _WIN32
    for (int i = 0; i < 10; i++) {
        char name[64];
        snprintf(name, sizeof name, "\\\\.\\pipe\\discord-ipc-%d", i);
        if ((c->pipe = x2_pipe_open(name))) return true;
    }
    return false;
#else
    const char *roots[] = {getenv("XDG_RUNTIME_DIR"), getenv("TMPDIR"), getenv("TMP"), getenv("TEMP"), "/tmp"};
    /* the plain client, then Flatpak's and Snap's sandboxes (Linux) */
    const char *subs[] = {"", "app/com.discordapp.Discord/", "snap.discord/"};
    for (size_t r = 0; r < sizeof roots / sizeof roots[0]; r++) {
        if (!roots[r] || !*roots[r]) continue;
        for (size_t s = 0; s < sizeof subs / sizeof subs[0]; s++)
            for (int i = 0; i < 10; i++) {
                struct sockaddr_un a = {.sun_family = AF_UNIX};
                const char *root = roots[r];
                size_t n = strlen(root);
                int len = snprintf(a.sun_path, sizeof a.sun_path, "%s%s%sdiscord-ipc-%d", root,
                                   n && root[n - 1] == '/' ? "" : "/", subs[s], i);
                if (len < 0 || (size_t)len >= sizeof a.sun_path) continue;
                int fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (fd < 0) return false;
#ifdef SO_NOSIGPIPE /* macOS: a closed Discord must not kill the game with SIGPIPE */
                int one = 1;
                setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one);
#endif
                if (connect(fd, (struct sockaddr *)&a, sizeof a) == 0) {
                    c->fd = fd;
                    return true;
                }
                close(fd);
            }
    }
    return false;
#endif
}

static bool ipc_write(Ipc *c, const void *buf, size_t n) {
#ifdef _WIN32
    return x2_pipe_write(c->pipe, buf, n);
#else
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
    for (size_t done = 0; done < n;) {
        ssize_t k = send(c->fd, (const char *)buf + done, n - done, MSG_NOSIGNAL);
        if (k <= 0) return false;
        done += (size_t)k;
    }
    return true;
#endif
}

static bool ipc_read(Ipc *c, void *buf, size_t n) {
#ifdef _WIN32
    return x2_pipe_read(c->pipe, buf, n);
#else
    for (size_t done = 0; done < n;) {
        ssize_t k = recv(c->fd, (char *)buf + done, n - done, 0);
        if (k <= 0) return false;
        done += (size_t)k;
    }
    return true;
#endif
}

static void ipc_close(Ipc *c) {
#ifdef _WIN32
    x2_pipe_close(c->pipe);
#else
    close(c->fd);
#endif
}

static bool send_frame(Ipc *c, uint32_t op, const char *json) {
    uint32_t len = (uint32_t)strlen(json);
    unsigned char head[8] = {(unsigned char)op,         (unsigned char)(op >> 8),  (unsigned char)(op >> 16),
                             (unsigned char)(op >> 24), (unsigned char)len,        (unsigned char)(len >> 8),
                             (unsigned char)(len >> 16), (unsigned char)(len >> 24)};
    return ipc_write(c, head, sizeof head) && ipc_write(c, json, len);
}

/* one frame into buf (cut to cap - 1 bytes, the rest read and dropped), NUL-terminated */
static bool read_frame(Ipc *c, uint32_t *op, char *buf, size_t cap) {
    unsigned char head[8];
    if (!ipc_read(c, head, sizeof head)) return false;
    *op = head[0] | head[1] << 8 | head[2] << 16 | (uint32_t)head[3] << 24;
    uint32_t len = head[4] | head[5] << 8 | head[6] << 16 | (uint32_t)head[7] << 24;
    size_t keep = len < cap - 1 ? len : cap - 1;
    if (!ipc_read(c, buf, keep)) return false;
    buf[keep] = 0;
    for (uint32_t left = len - (uint32_t)keep; left;) {
        char skip[256];
        uint32_t k = left < sizeof skip ? left : (uint32_t)sizeof skip;
        if (!ipc_read(c, skip, k)) return false;
        left -= k;
    }
    return true;
}

/* s as a JSON string's contents */
static void json_escape(const char *s, char *out, size_t cap) {
    size_t n = 0;
    for (; *s && n + 7 < cap; s++) {
        unsigned char ch = (unsigned char)*s;
        if (ch == '"' || ch == '\\') {
            out[n++] = '\\';
            out[n++] = (char)ch;
        } else if (ch < 0x20) {
            n += (size_t)snprintf(out + n, cap - n, "\\u%04x", ch);
        } else {
            out[n++] = (char)ch;
        }
    }
    out[n] = 0;
}

static char activity[1024];

static void *presence_thread(void *arg) {
    (void)arg;
    bool shown = false;
    for (;;) {
        Ipc c;
        if (ipc_open(&c)) {
            char reply[2048];
            uint32_t op = 0;
            /* the handshake's answer is a READY event (opcode 1); a closed or refused one ends it */
            bool ok = send_frame(&c, 0, "{\"v\":1,\"client_id\":\"" DISCORD_APP_ID "\"}") &&
                      read_frame(&c, &op, reply, sizeof reply) && op == 1 && send_frame(&c, 1, activity) &&
                      read_frame(&c, &op, reply, sizeof reply);
            if (ok && strstr(reply, "\"evt\":\"ERROR\"")) {
                x2_log("discord: activity refused: %.300s", reply);
                ok = false;
            } else if (ok && !shown) {
                x2_log("discord: showing what is being played");
                shown = true;
            }
            /* hold the connection (the activity lasts while it is open) until Discord closes it */
            while (ok && read_frame(&c, &op, reply, sizeof reply)) {
                if (op == 3) { /* PING: answer with PONG and the same data */
                    if (!send_frame(&c, 4, reply)) break;
                } else if (op == 2) { /* CLOSE */
                    break;
                }
            }
            ipc_close(&c);
        }
        SDL_Delay(20000);
    }
    return NULL;
}

void x2_discord_start(void) {
    const char *e = getenv("X2_DISCORD");
    if ((e && !strcmp(e, "0")) || getenv("X2_NOPRESENT")) return;
    const char *title = x2_game && x2_game->title ? x2_game->title : x2_game ? x2_game->id : "a game";
    char t[256];
    json_escape(title, t, sizeof t);
    snprintf(activity, sizeof activity,
             "{\"cmd\":\"SET_ACTIVITY\",\"nonce\":\"1\",\"args\":{\"pid\":%d,\"activity\":{\"details\":\"%s\","
             "\"timestamps\":{\"start\":%lld},\"assets\":{\"large_image\":\"icon\",\"large_text\":\"Type X2 "
             "Recomp\"},\"buttons\":[{\"label\":\"Type X2 Recomp\",\"url\":\"https://x2recomp.pablosouza.dev/\"}]}}}",
             (int)getpid(), t, (long long)time(NULL));
    pthread_t th;
    if (x2_spawn(&th, NULL, presence_thread, NULL) == 0) pthread_detach(th);
}
