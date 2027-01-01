/* GL backend: shaders, programs, vertex declarations, render state, draws. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "../core.h"
#include "gfx.h"
#include "gfx_cmd.h"
#include "gl.h"
#include "sm3_glsl.h"

#ifdef X2_GLES
#define GLES_FLAG true
#else
#define GLES_FLAG false
#define glDepthRangef(a, b) glDepthRange(a, b)
#endif

#define MAX_IDS (1u << 20)

void gfx_gl_bind_target(const GfxState *st);
u32 gfx_gl_target_scale(const GfxState *st);
GLuint gfx_gl_texture(GfxId id);
GLenum gfx_gl_texture_target(GfxId id); /* GL_TEXTURE_2D or GL_TEXTURE_CUBE_MAP */
bool gfx_gl_texture_is_depth(GfxId id);
GLuint gfx_gl_buffer(GfxId id);
const u8 *gfx_gl_buffer_shadow(GfxId id, u32 *size);

/* GL state cache: the state the last draw left in the context (reset per frame) */
static GLuint cur_prog;
static bool cur_prog_valid;

/* ---- shaders -------------------------------------------------------------------- */
typedef struct {
    GLuint sh;
    struct {
        u32 var;
        GLuint sh;
    } *vars; /* pixel shader variants (VAR_* bits), compiled on demand */
    u32 nvars;
    Sm3Info info;
    bool ok;      /* translated (and, once compiled, compiled) */
    bool pixel;
    GfxId id;
    u32 serial;
    char *glsl;  /* translated source, printed by F9 captures */
    bool logged; /* source already printed in a capture */
} Shader;
static Shader *shaders[MAX_IDS];
static u32 shader_serial;

static GLuint compile(GLenum kind, const char *src, char *log, size_t loglen) {
    GLuint s = glCreateShader(kind);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(s, (GLsizei)loglen, NULL, log);
        glDeleteShader(s);
        return 0;
    }
    return s;
}

void gfx_gl_shader_create(GfxId id, bool pixel, const u32 *tok, u32 n) {
    if (id >= MAX_IDS) return;
    Shader *s = calloc(1, sizeof *s);
    s->serial = ++shader_serial;
    char *glsl = NULL, err[256] = "";
    bool ok;
    if (n > 3 && (tok[1] & 0xFFFF) == 0xFFFE && tok[2] == 0x4C484258u) { /* x2 HLSL blob */
        const char *entry = (const char *)&tok[3];
        const char *src = (const char *)&tok[11];
        ok = hlsl_to_glsl(src, entry, pixel, GLES_FLAG, &glsl, &s->info, err, sizeof err);
    } else {
        ok = sm3_to_glsl(tok, n, GLES_FLAG, &glsl, &s->info, err, sizeof err);
    }
    if (!ok) x2_log("gfx: shader %u translation incomplete: %s", id, err);
    /* compiled on first use (see shader_compile): games create far more shaders
     * than a scene draws with, and a cached program binary needs none of them */
    s->id = id;
    s->pixel = pixel;
    s->ok = glsl != NULL;
    if (s->ok && (x2_log_level >= 3 || (getenv("X2_SHADERLOG") && (u32)atoi(getenv("X2_SHADERLOG")) == id))) x2_log("gfx: shader %u:\n%s", id, glsl);
    s->glsl = glsl;
    shaders[id] = s;
}
/* pixel shader variants, compiled on demand: VAR_ATEST compiles the alpha test
 * in (a shader that may discard loses early depth and Mali's hidden-surface
 * removal), VAR_MEDIUMP makes the maths fp16, VAR_SHADOW0 << n reads sampler n
 * (bound to a depth texture) as a shadow map compare, as Metal and Vulkan do */
enum { VAR_ATEST = 1, VAR_MEDIUMP = 2, VAR_SHADOW0 = 4 };
static GLuint *shader_slot(Shader *s, u32 var) {
    if (!var) return &s->sh;
    for (u32 i = 0; i < s->nvars; i++)
        if (s->vars[i].var == var) return &s->vars[i].sh;
    void *grown = realloc(s->vars, (s->nvars + 1) * sizeof *s->vars);
    if (!grown) x2_fatal("gfx: out of memory");
    s->vars = grown;
    s->vars[s->nvars].var = var;
    s->vars[s->nvars].sh = 0;
    return &s->vars[s->nvars++].sh;
}
static bool shader_compile(Shader *s, u32 var) {
    GLuint *sh = shader_slot(s, var);
    if (*sh) return true;
    char log[2048] = "";
    if (var) {
        /* the variant's defines right after the #version line */
        char defs[512];
        int dn = snprintf(defs, sizeof defs, "%s%s", var & VAR_ATEST ? "#define X2_ATEST 1\n" : "",
                          var & VAR_MEDIUMP ? "#define X2_MEDIUMP 1\n" : "");
        for (int i = 0; i < 16; i++)
            if (var & VAR_SHADOW0 << i)
                dn += snprintf(defs + dn, sizeof defs - (size_t)dn, "#define X2_SHADOW%d 1\n", i);
        const char *nl = strchr(s->glsl, '\n');
        size_t at = nl ? (size_t)(nl - s->glsl) + 1 : 0, n = strlen(s->glsl);
        char *src = malloc(n + (size_t)dn + 1);
        memcpy(src, s->glsl, at);
        memcpy(src + at, defs, (size_t)dn);
        memcpy(src + at + dn, s->glsl + at, n - at + 1);
        *sh = compile(GL_FRAGMENT_SHADER, src, log, sizeof log);
        free(src);
    } else {
        *sh = compile(s->pixel ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER, s->glsl, log, sizeof log);
    }
    if (!*sh) {
        x2_log("gfx: shader %u failed to compile:\n%s\n--- source ---\n%s", s->id, log, s->glsl);
        s->ok = false;
    }
    return *sh != 0;
}

void gfx_gl_shader_destroy(GfxId id) {
    Shader *s = id < MAX_IDS ? shaders[id] : NULL;
    if (!s) return;
    if (s->sh) glDeleteShader(s->sh);
    for (u32 v = 0; v < s->nvars; v++)
        if (s->vars[v].sh) glDeleteShader(s->vars[v].sh);
    free(s->vars);
    free(s->glsl);
    free(s);
    shaders[id] = NULL;
}

/* ---- programs ------------------------------------------------------------------- */
typedef struct Prog {
    u32 vs_serial, ps_serial;
    u32 var;
    GLuint prog;
    GLint vs_c, ps_c, vs_i, ps_i, vs_b, ps_b, vp_fix, bgra, alpha_func, alpha_ref;
    GLsizei vs_count, ps_count; /* float constants the shaders read (uploaded per draw) */
    u32 const_version;
    u32 uni_set; /* cached dynamic uniforms: 1 vp_fix, 2 alpha_func, 4 alpha_ref, 8 bgra */
    float vp_fx, vp_fy, alpha_ref_v;
    GLint alpha_func_v, bgra_v;
    struct Prog *next;
} Prog;
#define PROG_BUCKETS 1024
static Prog *progs[PROG_BUCKETS];

/* ---- program binary cache ------------------------------------------------------------
 * Linked programs are saved as driver binaries (<dir>/<hash>.bin, hash of both
 * GLSL sources and the driver identity) and loaded instead of compiling and
 * linking on later runs: compiling a stage's shaders on first use stalled a
 * frame for 200-700 ms on a Mali-G57. The front end sets the directory. */
char gfx_gl_cache_dir[512];
static u64 fnv1a(const char *s, u64 h) {
    for (; *s; s++) h = (h ^ (u8)*s) * 0x100000001b3ull;
    return (h ^ 0xff) * 0x100000001b3ull; /* separator */
}
static u64 program_key(const Shader *vs, const Shader *ps, u32 var) {
    static u64 driver;
    if (!driver) {
        driver = fnv1a((const char *)glGetString(GL_RENDERER), 0xcbf29ce484222325ull);
        driver = fnv1a((const char *)glGetString(GL_VERSION), driver);
    }
    u64 k = fnv1a(ps->glsl, fnv1a(vs->glsl, driver));
    if (var & VAR_ATEST) k = fnv1a("X2_ATEST", k);
    if (var & VAR_MEDIUMP) k = fnv1a("X2_MEDIUMP", k);
    if (var >> 2) {
        char b[24];
        snprintf(b, sizeof b, "X2_SHADOW%x", var >> 2);
        k = fnv1a(b, k);
    }
    return k;
}
static bool program_load(GLuint pr, u64 key) {
#ifdef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
    char path[640];
    snprintf(path, sizeof path, "%s/%016llx.bin", gfx_gl_cache_dir, (unsigned long long)key);
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    u32 fmt = 0;
    fseek(f, 0, SEEK_END);
    long n = ftell(f) - 4;
    fseek(f, 0, SEEK_SET);
    void *data = n > 0 ? malloc((size_t)n) : NULL;
    bool ok = data && fread(&fmt, 4, 1, f) == 1 && fread(data, 1, (size_t)n, f) == (size_t)n;
    fclose(f);
    if (ok) {
        glProgramBinary(pr, (GLenum)fmt, data, (GLsizei)n);
        GLint linked = 0;
        glGetProgramiv(pr, GL_LINK_STATUS, &linked);
        ok = linked != 0; /* a driver update invalidates binaries: compile again */
    }
    free(data);
    return ok;
#else
    (void)pr; (void)key;
    return false;
#endif
}
static void program_save(GLuint pr, u64 key) {
#ifdef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
    GLint n = 0;
    glGetProgramiv(pr, GL_PROGRAM_BINARY_LENGTH, &n);
    if (n <= 0) return;
    void *data = malloc((size_t)n);
    GLenum fmt = 0;
    GLsizei got = 0;
    glGetProgramBinary(pr, n, &got, &fmt, data);
    char path[640], tmp[660];
    snprintf(path, sizeof path, "%s/%016llx.bin", gfx_gl_cache_dir, (unsigned long long)key);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = got > 0 ? fopen(tmp, "wb") : NULL;
    if (f) {
        u32 f32 = (u32)fmt;
        bool ok = fwrite(&f32, 4, 1, f) == 1 && fwrite(data, 1, (size_t)got, f) == (size_t)got;
        ok = fclose(f) == 0 && ok;
        if (ok) rename(tmp, path); else remove(tmp);
    }
    free(data);
#else
    (void)pr; (void)key;
#endif
}

static Prog *get_program(Shader *vs, Shader *ps, u32 var) {
    u32 h = (vs->serial * 2654435761u ^ ps->serial ^ var * 0x9E37u) % PROG_BUCKETS;
    for (Prog *p = progs[h]; p; p = p->next)
        if (p->vs_serial == vs->serial && p->ps_serial == ps->serial && p->var == var) return p->prog ? p : NULL;
    Prog *p = calloc(1, sizeof *p);
    p->vs_serial = vs->serial;
    p->ps_serial = ps->serial;
    p->var = var;
    p->next = progs[h];
    progs[h] = p;
    GLuint pr = glCreateProgram();
    static int formats = -1;
    if (formats < 0) {
        formats = 0;
#ifdef GL_NUM_PROGRAM_BINARY_FORMATS
        glGetIntegerv(GL_NUM_PROGRAM_BINARY_FORMATS, &formats);
#endif
        if (gfx_gl_cache_dir[0] && !formats) x2_log("gfx: the driver has no program binary formats: no shader cache");
    }
    bool cache = gfx_gl_cache_dir[0] != 0 && formats > 0;
    u64 key = cache ? program_key(vs, ps, var) : 0;
    static u32 hits, misses;
    if (cache && program_load(pr, key)) {
        hits++;
    } else {
        if (!shader_compile(vs, 0) || !shader_compile(ps, var)) {
            glDeleteProgram(pr);
            return NULL;
        }
#ifdef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
        if (cache) glProgramParameteri(pr, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
#endif
        glAttachShader(pr, vs->sh);
        glAttachShader(pr, *shader_slot(ps, var));
        glLinkProgram(pr);
        GLint ok = 0;
        glGetProgramiv(pr, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[1024];
            glGetProgramInfoLog(pr, sizeof log, NULL, log);
            x2_log("gfx: program link failed: %s", log);
            glDeleteProgram(pr);
            return NULL;
        }
        if (cache) {
            program_save(pr, key);
            misses++;
        }
    }
    if (cache && (hits + misses) % 64 == 0) x2_log("gfx: program cache: %u loaded, %u compiled", hits, misses);
    p->prog = pr;
    p->vs_count = vs->info.const_count < GFX_VS_CONSTS ? vs->info.const_count : GFX_VS_CONSTS;
    p->ps_count = ps->info.const_count < GFX_PS_CONSTS ? ps->info.const_count : GFX_PS_CONSTS;
    glUseProgram(pr);
    p->vs_c = glGetUniformLocation(pr, "vs_c");
    p->ps_c = glGetUniformLocation(pr, "ps_c");
    p->vs_i = glGetUniformLocation(pr, "vs_i");
    p->ps_i = glGetUniformLocation(pr, "ps_i");
    p->vs_b = glGetUniformLocation(pr, "vs_b");
    p->ps_b = glGetUniformLocation(pr, "ps_b");
    p->vp_fix = glGetUniformLocation(pr, "u_vp_fix");
    p->bgra = glGetUniformLocation(pr, "u_bgra_mask");
    p->alpha_func = glGetUniformLocation(pr, "u_alpha_func");
    p->alpha_ref = glGetUniformLocation(pr, "u_alpha_ref");
    for (int i = 0; i < 16; i++) {
        char n[8];
        snprintf(n, sizeof n, "s%d", i);
        GLint l = glGetUniformLocation(pr, n);
        if (l >= 0) glUniform1i(l, i);
    }
    cur_prog = pr;
    cur_prog_valid = true;
    return p;
}

/* ---- constants -------------------------------------------------------------------- */
static float vsc[GFX_VS_CONSTS][4], psc[GFX_PS_CONSTS][4];
static u32 const_version = 1;

void gfx_gl_consts(bool pixel, u32 start, const float *v, u32 count) {
    u32 max = pixel ? GFX_PS_CONSTS : GFX_VS_CONSTS;
    if (start >= max) return;
    if (start + count > max) count = max - start;
    memcpy(pixel ? psc[start] : vsc[start], v, count * 16);
    const_version++;
}
/* integer / boolean constants (D3D Set*ShaderConstantI / B), uploaded with the floats */
static s32 vsi[16][4], psi[16][4], vsb[16], psb[16];
void gfx_gl_consts_ib(bool pixel, bool boolean, u32 start, const int32_t *v, u32 count) {
    if (start >= 16) return;
    if (start + count > 16) count = 16 - start;
    if (boolean) memcpy(pixel ? &psb[start] : &vsb[start], v, count * 4);
    else memcpy(pixel ? psi[start] : vsi[start], v, count * 16);
    const_version++;
}

/* ---- vertex declarations ------------------------------------------------------ */
typedef struct {
    u16 stream, offset;
    u8 type, method, usage, index;
} Elem;
typedef struct {
    Elem e[64];
    u32 n;
} Decl;
static Decl *decls[MAX_IDS];

void gfx_gl_decl_create(GfxId id, const u8 *el, u32 count) {
    if (id >= MAX_IDS) return;
    Decl *d = calloc(1, sizeof *d);
    for (u32 i = 0; i < count && i < 64; i++) {
        Elem *e = &d->e[d->n];
        memcpy(&e->stream, el + 8 * i, 2);
        memcpy(&e->offset, el + 8 * i + 2, 2);
        e->type = el[8 * i + 4];
        e->method = el[8 * i + 5];
        e->usage = el[8 * i + 6];
        e->index = el[8 * i + 7];
        if (e->stream == 0xFF) break;
        d->n++;
    }
    decls[id] = d;
}

static bool attrib_format(u8 type, GLint *size, GLenum *gtype, GLboolean *norm, bool *bgra) {
    *bgra = false;
    *norm = GL_FALSE;
    switch (type) {
        case 0: *size = 1; *gtype = GL_FLOAT; return true;
        case 1: *size = 2; *gtype = GL_FLOAT; return true;
        case 2: *size = 3; *gtype = GL_FLOAT; return true;
        case 3: *size = 4; *gtype = GL_FLOAT; return true;
        case 4: *size = 4; *gtype = GL_UNSIGNED_BYTE; *norm = GL_TRUE; *bgra = true; return true;
        case 5: *size = 4; *gtype = GL_UNSIGNED_BYTE; return true;
        case 6: *size = 2; *gtype = GL_SHORT; return true;
        case 7: *size = 4; *gtype = GL_SHORT; return true;
        case 8: *size = 4; *gtype = GL_UNSIGNED_BYTE; *norm = GL_TRUE; return true;
        case 9: *size = 2; *gtype = GL_SHORT; *norm = GL_TRUE; return true;
        case 10: *size = 4; *gtype = GL_SHORT; *norm = GL_TRUE; return true;
        case 11: *size = 2; *gtype = GL_UNSIGNED_SHORT; *norm = GL_TRUE; return true;
        case 12: *size = 4; *gtype = GL_UNSIGNED_SHORT; *norm = GL_TRUE; return true;
        case 13: *size = 4; *gtype = GL_UNSIGNED_INT_2_10_10_10_REV; return true;
        case 14: *size = 4; *gtype = GL_INT_2_10_10_10_REV; *norm = GL_TRUE; return true;
        case 15: *size = 2; *gtype = GL_HALF_FLOAT; return true;
        case 16: *size = 4; *gtype = GL_HALF_FLOAT; return true;
        default: return false;
    }
}

/* ---- state translation -------------------------------------------------------- */
static GLenum cmp_func(u32 f) { return f >= 1 && f <= 8 ? GL_NEVER + (f - 1) : GL_ALWAYS; }
static GLenum blend_factor(u32 f) {
    switch (f) {
        case 1: return GL_ZERO;
        case 2: return GL_ONE;
        case 3: return GL_SRC_COLOR;
        case 4: return GL_ONE_MINUS_SRC_COLOR;
        case 5: return GL_SRC_ALPHA;
        case 6: return GL_ONE_MINUS_SRC_ALPHA;
        case 7: return GL_DST_ALPHA;
        case 8: return GL_ONE_MINUS_DST_ALPHA;
        case 9: return GL_DST_COLOR;
        case 10: return GL_ONE_MINUS_DST_COLOR;
        case 11: return GL_SRC_ALPHA_SATURATE;
        case 14: return GL_CONSTANT_COLOR;
        case 15: return GL_ONE_MINUS_CONSTANT_COLOR;
        default: return GL_ONE;
    }
}
static GLenum blend_op(u32 o) {
    switch (o) {
        case 2: return GL_FUNC_SUBTRACT;
        case 3: return GL_FUNC_REVERSE_SUBTRACT;
        case 4: return GL_MIN;
        case 5: return GL_MAX;
        default: return GL_FUNC_ADD;
    }
}
static GLenum stencil_op(u32 o) {
    switch (o) {
        case 1: return GL_KEEP;
        case 2: return GL_ZERO;
        case 3: return GL_REPLACE;
        case 4: return GL_INCR;
        case 5: return GL_DECR;
        case 6: return GL_INVERT;
        case 7: return GL_INCR_WRAP;
        case 8: return GL_DECR_WRAP;
        default: return GL_KEEP;
    }
}
#ifdef GL_CLAMP_TO_BORDER
#define X2_GL_CLAMP_TO_BORDER GL_CLAMP_TO_BORDER
#else
#define X2_GL_CLAMP_TO_BORDER 0x812D /* GLES 3.2 / EXT_texture_border_clamp */
#endif
#ifndef GL_TEXTURE_BORDER_COLOR
#define GL_TEXTURE_BORDER_COLOR 0x1004
#endif
static GLenum address(u32 a) {
    switch (a) {
        case 2: return GL_MIRRORED_REPEAT;
        case 4: return X2_GL_CLAMP_TO_BORDER; /* D3DTADDRESS_BORDER: D3DSAMP_BORDERCOLOR outside [0,1] */
        case 3: case 5: return GL_CLAMP_TO_EDGE;
        default: return GL_REPEAT;
    }
}

typedef struct {
    u32 key, border;
    GLuint s;
} SamplerEntry;
static SamplerEntry samplers[512];
static u32 nsamplers;
/* direct-mapped front for the linear list: a draw samples up to 4 units, 900 draws a frame */
static SamplerEntry samp_cache[256];

/* cmp: a shadow map's compare sampler (D3D9 on NVIDIA: the reference passes when <= the
 * stored depth, filtered as the hardware's PCF), as on Metal and Vulkan */
static GLuint get_sampler(const u32 *ss, bool cmp) {
    u32 mag = ss[5], min = ss[6], mip = ss[7];
    u32 key = (ss[1] & 7) | (ss[2] & 7) << 3 | (ss[3] & 7) << 6 | (mag & 3) << 9 | (min & 3) << 11 | (mip & 3) << 13 |
              (u32)cmp << 15;
    u32 border = ss[4]; /* D3DCOLOR ARGB */
    u32 h = ((key * 2654435761u) ^ (border * 2246822519u)) >> 24;
    if (samp_cache[h].s && samp_cache[h].key == key && samp_cache[h].border == border) return samp_cache[h].s;
    for (u32 i = 0; i < nsamplers; i++)
        if (samplers[i].key == key && samplers[i].border == border) {
            samp_cache[h] = samplers[i];
            return samplers[i].s;
        }
    GLuint s;
    glGenSamplers(1, &s);
    glSamplerParameteri(s, GL_TEXTURE_WRAP_S, (GLint)address(ss[1]));
    glSamplerParameteri(s, GL_TEXTURE_WRAP_T, (GLint)address(ss[2]));
    glSamplerParameteri(s, GL_TEXTURE_WRAP_R, (GLint)address(ss[3]));
    if (ss[1] == 4 || ss[2] == 4 || ss[3] == 4) {
        float bc[4] = {(float)(border >> 16 & 255) / 255.0f, (float)(border >> 8 & 255) / 255.0f, (float)(border & 255) / 255.0f,
                       (float)(border >> 24) / 255.0f};
        /* Samurai Shodown EoD's stages set 1.0f's bits (0x3f800000) and read the red as the
         * depth beyond their shadow map: white, as meant (Metal, Vulkan); a compare reads red */
        if (border == 0x3f800000u) bc[0] = bc[1] = bc[2] = bc[3] = 1.0f;
        if (cmp) bc[0] = bc[1] = bc[2] = bc[3] = (border >> 16 & 0xFF) >= 0x80 ? 1.0f : 0.0f;
        glSamplerParameterfv(s, GL_TEXTURE_BORDER_COLOR, bc);
    }
    if (cmp) {
        glSamplerParameteri(s, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        glSamplerParameteri(s, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    }
    glSamplerParameteri(s, GL_TEXTURE_MAG_FILTER, mag >= 2 ? GL_LINEAR : GL_NEAREST);
    GLint mf;
    if (mip == 0) mf = min >= 2 ? GL_LINEAR : GL_NEAREST;
    else if (mip == 1) mf = min >= 2 ? GL_LINEAR_MIPMAP_NEAREST : GL_NEAREST_MIPMAP_NEAREST;
    else mf = min >= 2 ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;
    glSamplerParameteri(s, GL_TEXTURE_MIN_FILTER, mf);
    if (nsamplers < 512) samplers[nsamplers++] = (SamplerEntry){key, border, s};
    samp_cache[h] = (SamplerEntry){key, border, s};
    return s;
}

static GLuint vao, scratch_vbo, scratch_ibo, black_tex;
/* ---- GL state cache -------------------------------------------------------------
 * A draw commands ~25 GL functions whose state often already matches, and each call
 * costs a few microseconds of CPU in Mali's GL driver (KOF '98 UM FE's fight draws
 * ~900 times a frame). The cache remembers what the context holds; state changed
 * outside the draw path either invalidates the affected parts or is noted as it
 * happens. Reset per frame in gfx_gl_draw_frame_begin(). */
static int cur_active;       /* texture unit the context has active; 0 outside draws */
static bool tex_units_clean; /* units 0-15 unbound 2D (gfx_gl_unbind_textures ran) */
static GLuint cur_array_buf;
static bool cur_array_buf_valid;
static GLuint cur_ebo; /* element binding of our VAO */
static bool cur_ebo_valid;
static bool cur_vao_ours;
static u32 attrib_enabled;   /* locations enabled in our VAO */
static u32 attrib_generic;   /* locations given the default generic value */
static u32 attrib_ptr_valid; /* locations whose AttrCache matches the VAO */
typedef struct {
    GLuint buf;
    GLint size;
    GLenum type;
    GLboolean norm;
    GLint stride;
    uintptr_t off;
} AttrCache;
static AttrCache attrib_cache[16];

static void bind_array_buffer(GLuint b) {
    if (!cur_array_buf_valid || cur_array_buf != b) {
        glBindBuffer(GL_ARRAY_BUFFER, b);
        cur_array_buf = b;
        cur_array_buf_valid = true;
    }
}
static void bind_element_buffer(GLuint b) {
    if (!cur_ebo_valid || cur_ebo != b) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, b);
        cur_ebo = b;
        cur_ebo_valid = true;
    }
}
static void use_unit(int i) {
    if (cur_active != i) {
        glActiveTexture(GL_TEXTURE0 + (GLenum)i);
        cur_active = i;
    }
}

/* ---- streaming ring for dynamic buffers ------------------------------------
 * Draws that read a dynamic buffer (gfx_gl.c: rewritten more than once) copy
 * the vertex/index range they use from the buffer's shadow into a ring that is
 * written unsynchronized and orphaned when full, so the GPU is never waited on. */
#define RING_SIZE (8u << 20)
static GLuint ring_buf[2]; /* [0] vertices, [1] indices */
static u32 ring_pos[2];
static u32 ring_put(int r, const void *data, u32 len, u32 align) {
    GLenum tgt = r ? GL_ELEMENT_ARRAY_BUFFER : GL_ARRAY_BUFFER;
    if (!ring_buf[r]) {
        glGenBuffers(1, &ring_buf[r]);
        if (r)
            bind_element_buffer(ring_buf[r]);
        else
            bind_array_buffer(ring_buf[r]);
        glBufferData(tgt, RING_SIZE, NULL, GL_STREAM_DRAW);
    } else if (r)
        bind_element_buffer(ring_buf[r]);
    else
        bind_array_buffer(ring_buf[r]);
    if (!len || len > RING_SIZE) return ~0u;
    u32 pos = (ring_pos[r] + align - 1) / align * align;
    if (pos + len > RING_SIZE) { /* orphan: fresh storage, no wait for queued draws */
        glBufferData(tgt, RING_SIZE, NULL, GL_STREAM_DRAW);
        pos = 0;
    }
    void *p = glMapBufferRange(tgt, pos, len, GL_MAP_WRITE_BIT | GL_MAP_UNSYNCHRONIZED_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
    if (!p) return ~0u;
    memcpy(p, data, len);
    glUnmapBuffer(tgt);
    ring_pos[r] = pos + len;
    return pos;
}

/* texture bound on each unit by draws (other code resets it via gfx_gl_unbind_textures) */
static GLuint unit_tex[16];  /* GL_TEXTURE_2D binding */
static GLuint unit_cube[16]; /* GL_TEXTURE_CUBE_MAP binding */
static u8 unit_cube_valid[16];
static GLuint unit_samp[16]; /* sampler object bound to the unit */
static u8 unit_samp_valid[16];
/* unbind every unit: call after code outside the draw path binds textures */
void gfx_gl_unbind_textures(void) {
    for (int i = 0; i < 16; i++) {
        glActiveTexture(GL_TEXTURE0 + (GLenum)i);
        glBindTexture(GL_TEXTURE_2D, 0);
        unit_tex[i] = 0;
        unit_cube_valid[i] = 0;
        unit_samp_valid[i] = 0;
    }
    glActiveTexture(GL_TEXTURE0);
    cur_active = 0;
    tex_units_clean = true;
}
static bool draw_inited;

static void draw_init(void) {
    draw_inited = true;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &scratch_vbo);
    glGenBuffers(1, &scratch_ibo);
    glGenTextures(1, &black_tex);
    glBindTexture(GL_TEXTURE_2D, black_tex);
    u32 px = 0; /* transparent black: BlazBlue CT uses an empty sampler's alpha 0 to skip a stage overlay */
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &px);
    /* fresh VAO: nothing enabled, no cached buffer bindings; the bind above touched unit 0 */
    attrib_enabled = 0;
    attrib_generic = 0;
    attrib_ptr_valid = 0;
    cur_vao_ours = false;
    cur_ebo_valid = false;
    unit_tex[0] = black_tex;
}

/* state changes made by gfx_gl.c's replay commands (they run between draws) */
void gfx_gl_draw_note_tex(GLenum target, GLuint tex) {
    if (target == GL_TEXTURE_2D)
        unit_tex[cur_active] = tex;
    else if (target == GL_TEXTURE_CUBE_MAP) {
        unit_cube[cur_active] = tex;
        unit_cube_valid[cur_active] = 1;
    }
}
void gfx_gl_draw_tex_deleted(GLuint tex) {
    for (int i = 0; i < 16; i++) {
        if (tex && unit_tex[i] == tex) unit_tex[i] = 0;
        if (tex && unit_cube_valid[i] && unit_cube[i] == tex) {
            unit_cube[i] = 0;
            unit_cube_valid[i] = 1;
        }
    }
}
void gfx_gl_draw_buffers_dirty(void) {
    cur_array_buf_valid = false;
    cur_ebo_valid = false;
    attrib_ptr_valid = 0; /* a deleted buffer resets attrib bindings in the VAO */
}

/* cached pieces of the render state apply_state() programs into GL */
enum {
    RS_VIEWPORT = 1u << 0,
    RS_DEPTHRANGE = 1u << 1,
    RS_SCISSOR = 1u << 2,
    RS_DEPTHTEST = 1u << 3,
    RS_DEPTHFUNC = 1u << 4,
    RS_DEPTHMASK = 1u << 5,
    RS_CULL = 1u << 6,
    RS_BLEND = 1u << 7,
    RS_BLEND_FUNC = 1u << 8,
    RS_BLEND_FUNC_SEP = 1u << 9,
    RS_BLEND_EQ = 1u << 10,
    RS_BLEND_EQ_SEP = 1u << 11,
    RS_BLEND_COLOR = 1u << 12,
    RS_COLMASK = 1u << 13,
    RS_STENCIL = 1u << 14,
    RS_STENCIL_FUNC = 1u << 15,
    RS_STENCIL_OP = 1u << 16,
    RS_STENCIL_MASK = 1u << 17,
};
static u32 rs_have;
static GLint c_vx, c_vy;
static GLsizei c_vw, c_vh;
static float c_zmin, c_zmax;
static GLboolean c_sc_on;
static GLint c_sx, c_sy;
static GLsizei c_sw, c_sh;
static GLboolean c_zt, c_zm;
static GLenum c_zf;
static GLboolean c_cull;
static GLenum c_cull_face;
static GLboolean c_bl;
static GLenum c_bs, c_bd, c_bas, c_bad, c_be, c_bae;
static float c_bc[4];
static GLboolean c_cm[4];
static GLboolean c_st;
static GLenum c_sf, c_so1, c_so2, c_so3;
static GLint c_sr;
static GLuint c_sm, c_swmask;

/* StretchRect from a plain texture into the bound render target (gfx_gl.c do_blit), drawn as a
 * sampled triangle as on Metal: a framebuffer blit would copy the stored texels, without the
 * swizzles sampling applies (BGRA kept in the game's byte order; X8R8G8B8's alpha, which D3D
 * reads as 1: Samurai Shodown's movie frames carry 0x80 there and its draw alpha-tests them).
 * uv: the source rectangle, 0-1. The caller sets the viewport; draws set every state again. */
void gfx_gl_draw_reset(void); /* below */
static GLuint copy_prog, copy_vao, copy_samp[2];
static GLint copy_uv = -1;
void gfx_gl_copy_texture(GLuint tex, bool linear, const float uv[4]) {
    if (!copy_prog) {
        const char *hdr = GLES_FLAG ? "#version 300 es\nprecision highp float;\n" : "#version 330 core\n";
        char vs[512], fs[256], log[512];
        snprintf(vs, sizeof vs,
                 "%suniform vec4 u_uv;\nout vec2 v_uv;\nvoid main() {\n"
                 "  vec2 p = vec2(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0);\n"
                 "  v_uv = mix(u_uv.xy, u_uv.zw, p * 0.5 + 0.5);\n  gl_Position = vec4(p, 0.0, 1.0);\n}\n",
                 hdr);
        snprintf(fs, sizeof fs,
                 "%suniform sampler2D u_tex;\nin vec2 v_uv;\nout vec4 o;\nvoid main() { o = texture(u_tex, v_uv); }\n",
                 hdr);
        GLuint v = compile(GL_VERTEX_SHADER, vs, log, sizeof log),
               f = v ? compile(GL_FRAGMENT_SHADER, fs, log, sizeof log) : 0;
        if (!v || !f) {
            x2_log("gfx: texture copy shader: %s", log);
            if (v) glDeleteShader(v);
            return;
        }
        copy_prog = glCreateProgram();
        glAttachShader(copy_prog, v);
        glAttachShader(copy_prog, f);
        glLinkProgram(copy_prog);
        glDeleteShader(v);
        glDeleteShader(f);
        glUseProgram(copy_prog);
        glUniform1i(glGetUniformLocation(copy_prog, "u_tex"), 0);
        copy_uv = glGetUniformLocation(copy_prog, "u_uv");
        glGenVertexArrays(1, &copy_vao); /* no attributes: positions come from gl_VertexID */
        glGenSamplers(2, copy_samp);
        for (int i = 0; i < 2; i++) {
            glSamplerParameteri(copy_samp[i], GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glSamplerParameteri(copy_samp[i], GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glSamplerParameteri(copy_samp[i], GL_TEXTURE_MIN_FILTER, i ? GL_LINEAR : GL_NEAREST);
            glSamplerParameteri(copy_samp[i], GL_TEXTURE_MAG_FILTER, i ? GL_LINEAR : GL_NEAREST);
        }
    }
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glUseProgram(copy_prog);
    glUniform4fv(copy_uv, 1, uv);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBindSampler(0, copy_samp[linear]);
    glBindVertexArray(copy_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    gfx_gl_draw_reset(); /* program, VAO, texture, sampler and render state changed behind the caches */
}

static void apply_state(const GfxState *st) {
    const u32 *rs = st->rs;
    /* the target may be rendered at another size than the game sees (backbuffer upscaling,
     * X2_SCENE_SCALE): scale in 1/256 */
    const u32 tsc = gfx_gl_target_scale(st);
    const float s = (float)tsc / GFX_SCALE_ONE;
    GLint vx = (GLint)(st->vp.x * s), vy = (GLint)(st->vp.y * s);
    GLsizei vw = (GLsizei)(st->vp.w * s), vh = (GLsizei)(st->vp.h * s);
    if (!(rs_have & RS_VIEWPORT) || vx != c_vx || vy != c_vy || vw != c_vw || vh != c_vh) {
        glViewport(vx, vy, vw, vh);
        c_vx = vx;
        c_vy = vy;
        c_vw = vw;
        c_vh = vh;
        rs_have |= RS_VIEWPORT;
    }
    if (!(rs_have & RS_DEPTHRANGE) || st->vp.minz != c_zmin || st->vp.maxz != c_zmax) {
        glDepthRangef(st->vp.minz, st->vp.maxz);
        c_zmin = st->vp.minz;
        c_zmax = st->vp.maxz;
        rs_have |= RS_DEPTHRANGE;
    }
    {
        GLboolean on = rs[174] != 0;
        GLint sx = 0, sy = 0;
        GLsizei sw = 0, sh = 0;
        if (on) {
            GLint x0 = (GLint)gfx_scale_px(st->scissor[0], tsc), y0 = (GLint)gfx_scale_px(st->scissor[1], tsc);
            GLint x1 = (GLint)gfx_scale_px(st->scissor[2], tsc), y1 = (GLint)gfx_scale_px(st->scissor[3], tsc);
            sx = x0;
            sy = y0;
            sw = x1 - x0;
            sh = y1 - y0;
        }
        if (!(rs_have & RS_SCISSOR) || on != c_sc_on ||
            (on && (sx != c_sx || sy != c_sy || sw != c_sw || sh != c_sh))) {
            if (on) {
                glEnable(GL_SCISSOR_TEST);
                glScissor(sx, sy, sw, sh);
            } else
                glDisable(GL_SCISSOR_TEST);
            c_sc_on = on;
            c_sx = sx;
            c_sy = sy;
            c_sw = sw;
            c_sh = sh;
            rs_have |= RS_SCISSOR;
        }
    }
    /* depth */
    GLboolean zt = rs[7] != 0 && st->ds ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_DEPTHTEST) || zt != c_zt) {
        if (zt)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
        c_zt = zt;
        rs_have |= RS_DEPTHTEST;
    }
    GLenum zf = cmp_func(rs[23]);
    if (!(rs_have & RS_DEPTHFUNC) || zf != c_zf) {
        glDepthFunc(zf);
        c_zf = zf;
        rs_have |= RS_DEPTHFUNC;
    }
    GLboolean zm = rs[14] && st->ds ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_DEPTHMASK) || zm != c_zm) {
        glDepthMask(zm);
        c_zm = zm;
        rs_have |= RS_DEPTHMASK;
    }
    /* cull: D3D's CW/CCW, mirrored by our Y flip */
    GLboolean cull = rs[22] != 1 ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_CULL) || cull != c_cull) {
        if (cull) {
            glEnable(GL_CULL_FACE);
            glFrontFace(GL_CCW);
            c_cull_face = rs[22] == 3 ? GL_BACK : GL_FRONT;
            glCullFace(c_cull_face);
        } else
            glDisable(GL_CULL_FACE);
        c_cull = cull;
        rs_have |= RS_CULL;
    } else if (cull) {
        GLenum cf = rs[22] == 3 ? GL_BACK : GL_FRONT;
        if (cf != c_cull_face) {
            glCullFace(cf);
            c_cull_face = cf;
        }
    }
    /* blend */
    GLboolean bl = rs[27] != 0 ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_BLEND) || bl != c_bl) {
        if (bl)
            glEnable(GL_BLEND);
        else
            glDisable(GL_BLEND);
        c_bl = bl;
        rs_have |= RS_BLEND;
    }
    if (bl) {
        bool sep = rs[206] != 0;
        GLenum fs = blend_factor(rs[19]), fd = blend_factor(rs[20]);
        if (sep) {
            GLenum bs = blend_factor(rs[207]), bd = blend_factor(rs[208]);
            if (!(rs_have & RS_BLEND_FUNC_SEP) || fs != c_bs || fd != c_bd || bs != c_bas || bd != c_bad) {
                glBlendFuncSeparate(fs, fd, bs, bd);
                c_bs = fs;
                c_bd = fd;
                c_bas = bs;
                c_bad = bd;
                rs_have |= RS_BLEND_FUNC_SEP;
                rs_have &= ~RS_BLEND_FUNC;
            }
            GLenum e1 = blend_op(rs[171]), e2 = blend_op(rs[209]);
            if (!(rs_have & RS_BLEND_EQ_SEP) || e1 != c_be || e2 != c_bae) {
                glBlendEquationSeparate(e1, e2);
                c_be = e1;
                c_bae = e2;
                rs_have |= RS_BLEND_EQ_SEP;
                rs_have &= ~RS_BLEND_EQ;
            }
        } else {
            if (!(rs_have & RS_BLEND_FUNC) || fs != c_bs || fd != c_bd) {
                glBlendFunc(fs, fd);
                c_bs = fs;
                c_bd = fd;
                rs_have |= RS_BLEND_FUNC;
                rs_have &= ~RS_BLEND_FUNC_SEP;
            }
            GLenum e1 = blend_op(rs[171]);
            if (!(rs_have & RS_BLEND_EQ) || e1 != c_be) {
                glBlendEquation(e1);
                c_be = e1;
                rs_have |= RS_BLEND_EQ;
                rs_have &= ~RS_BLEND_EQ_SEP;
            }
        }
        u32 bf = rs[193];
        float bc0 = (bf >> 16 & 0xFF) / 255.f, bc1 = (bf >> 8 & 0xFF) / 255.f, bc2 = (bf & 0xFF) / 255.f,
              bc3 = (bf >> 24) / 255.f;
        if (!(rs_have & RS_BLEND_COLOR) || bc0 != c_bc[0] || bc1 != c_bc[1] || bc2 != c_bc[2] || bc3 != c_bc[3]) {
            glBlendColor(bc0, bc1, bc2, bc3);
            c_bc[0] = bc0;
            c_bc[1] = bc1;
            c_bc[2] = bc2;
            c_bc[3] = bc3;
            rs_have |= RS_BLEND_COLOR;
        }
    }
    u32 cw = rs[168];
    GLboolean cm0 = cw & 1 ? GL_TRUE : GL_FALSE, cm1 = cw >> 1 & 1 ? GL_TRUE : GL_FALSE,
              cm2 = cw >> 2 & 1 ? GL_TRUE : GL_FALSE, cm3 = cw >> 3 & 1 ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_COLMASK) || cm0 != c_cm[0] || cm1 != c_cm[1] || cm2 != c_cm[2] || cm3 != c_cm[3]) {
        glColorMask(cm0, cm1, cm2, cm3);
        c_cm[0] = cm0;
        c_cm[1] = cm1;
        c_cm[2] = cm2;
        c_cm[3] = cm3;
        rs_have |= RS_COLMASK;
    }
    /* stencil */
    GLboolean stn = rs[52] != 0 ? GL_TRUE : GL_FALSE;
    if (!(rs_have & RS_STENCIL) || stn != c_st) {
        if (stn)
            glEnable(GL_STENCIL_TEST);
        else
            glDisable(GL_STENCIL_TEST);
        c_st = stn;
        rs_have |= RS_STENCIL;
    }
    if (stn) {
        GLenum sf = cmp_func(rs[56]);
        GLint sr = (GLint)rs[57];
        GLuint sm = rs[58];
        if (!(rs_have & RS_STENCIL_FUNC) || sf != c_sf || sr != c_sr || sm != c_sm) {
            glStencilFunc(sf, sr, sm);
            c_sf = sf;
            c_sr = sr;
            c_sm = sm;
            rs_have |= RS_STENCIL_FUNC;
        }
        GLenum so1 = stencil_op(rs[53]), so2 = stencil_op(rs[54]), so3 = stencil_op(rs[55]);
        if (!(rs_have & RS_STENCIL_OP) || so1 != c_so1 || so2 != c_so2 || so3 != c_so3) {
            glStencilOp(so1, so2, so3);
            c_so1 = so1;
            c_so2 = so2;
            c_so3 = so3;
            rs_have |= RS_STENCIL_OP;
        }
        GLuint sw = rs[59];
        if (!(rs_have & RS_STENCIL_MASK) || sw != c_swmask) {
            glStencilMask(sw);
            c_swmask = sw;
            rs_have |= RS_STENCIL_MASK;
        }
    }
}

/* called at the start of a replay batch: the frontend or platform blit may have changed any state */
void gfx_gl_draw_frame_begin(void) {
    if (!tex_units_clean) gfx_gl_unbind_textures();
    tex_units_clean = false;
    cur_prog_valid = false;
    cur_vao_ours = false;
    cur_array_buf_valid = false;
    rs_have = 0;
}

/* do_clear() changed these directly (masks forced to 1/0xFF, scissor off) */
void gfx_gl_draw_after_clear(void) { rs_have &= ~(RS_SCISSOR | RS_COLMASK | RS_DEPTHMASK | RS_STENCIL_MASK); }

/* a fresh GL context (reset/release): everything cached is gone */
void gfx_gl_draw_reset(void) {
    cur_prog_valid = false;
    cur_vao_ours = false;
    cur_array_buf_valid = false;
    cur_ebo_valid = false;
    attrib_enabled = 0;
    attrib_generic = 0;
    attrib_ptr_valid = 0;
    memset(unit_tex, 0, sizeof unit_tex);
    memset(unit_cube, 0, sizeof unit_cube);
    memset(unit_cube_valid, 0, sizeof unit_cube_valid);
    memset(unit_samp, 0, sizeof unit_samp);
    memset(unit_samp_valid, 0, sizeof unit_samp_valid);
    memset(samp_cache, 0, sizeof samp_cache);
    rs_have = 0;
    tex_units_clean = false;
    cur_active = 0;
}

static u32 prim_count_to_verts(u32 prim, u32 n) {
    switch (prim) {
        case 1: return n;
        case 2: return n * 2;
        case 3: return n + 1;
        case 4: return n * 3;
        case 5: case 6: return n + 2;
        default: return 0;
    }
}
static GLenum gl_prim(u32 prim) {
    switch (prim) {
        case 1: return GL_POINTS;
        case 2: return GL_LINES;
        case 3: return GL_LINE_STRIP;
        case 5: return GL_TRIANGLE_STRIP;
        case 6: return GL_TRIANGLE_FAN;
        default: return GL_TRIANGLES;
    }
}

static u32 warned_no_shader;

void gfx_gl_draw(const GfxState *st, u32 prim, u32 start, u32 count, bool indexed, s32 base, const u8 *up_verts,
                 u32 up_stride, const u8 *up_idx, u32 up_isz) {
    if (!draw_inited) draw_init();
    extern bool gfx_gl_drawlog;
    if (gfx_gl_drawlog)
        x2_log("draw prim %u start %u count %u idx %d up %d / vs %u ps %u decl %u rt0 %u rt1 %u ds %u tex0 %u tex1 %u "
               "vb0 %u "
               "stride %u / vp %.0f,%.0f %.0fx%.0f z %.2f-%.2f / blend %u %u-%u z %u func %u write %u cull %u atest %u "
               "cw %x",
               prim, start, count, indexed, up_verts != NULL, st->vs, st->ps, st->decl, st->rt[0], st->rt[1], st->ds,
               st->tex[0], st->tex[1], st->vb[0], st->vb_stride[0], st->vp.x, st->vp.y, st->vp.w, st->vp.h, st->vp.minz,
               st->vp.maxz, st->rs[27], st->rs[19], st->rs[20], st->rs[7], st->rs[23], st->rs[14], st->rs[22],
               st->rs[15], st->rs[168]);
    Shader *vs = st->vs < MAX_IDS ? shaders[st->vs] : NULL;
    Shader *ps = st->ps < MAX_IDS ? shaders[st->ps] : NULL;
    if (!vs || !ps || !vs->ok || !ps->ok) {
        if (!vs || !ps) {
            if (warned_no_shader++ < 5) x2_log("gfx: draw without %s shader (fixed function not implemented)", !vs ? "vertex" : "pixel");
        }
        return;
    }
    /* the alpha test is a shader variant: a shader that may discard turns off
     * early depth and hidden-surface removal on tile GPUs (Mali FPK), even when a
     * uniform skips the discard */
    u32 var = st->rs[15] && st->rs[25] != 8 /* ALWAYS */ ? VAR_ATEST : 0;
    if (GLES_FLAG) {
        /* fp16 pixel maths: 2.5-4% less GPU time in SSF4 fights, 10% in lighter
         * scenes (Mali-G57), no visible difference in SSF4 or KOF XIII.
         * X2_PS_MEDIUMP=0 turns it off; X2_AB_TEST=mediump alternates it (X2_AB) */
        static int mp = -1;
        if (mp < 0) {
            const char *t = getenv("X2_AB_TEST"), *e = getenv("X2_PS_MEDIUMP");
            mp = t && !strcmp(t, "mediump") ? 2 : e && !atoi(e) ? 0 : 1;
        }
        extern int gfx_gl_ab;
        if (mp == 1 || (mp == 2 && !gfx_gl_ab)) var |= VAR_MEDIUMP;
    }
    /* a sampler read only as a whole 2D coordinate and bound to a depth texture: a shadow map */
    for (u32 m = ps->info.samplers_shadow; m; m &= m - 1) {
        int i = __builtin_ctz(m);
        if (gfx_gl_texture_is_depth(st->tex[i])) var |= (u32)VAR_SHADOW0 << i;
    }
    Prog *pg = get_program(vs, ps, var);
    if (!pg) return;
    Decl *dc = st->decl < MAX_IDS ? decls[st->decl] : NULL;
    if (!dc) return;
    gfx_gl_bind_target(st);
    apply_state(st);
    if (!cur_prog_valid || cur_prog != pg->prog) {
        glUseProgram(pg->prog);
        cur_prog = pg->prog;
        cur_prog_valid = true;
    }
    if (pg->const_version != const_version) {
        if (pg->vs_c >= 0 && pg->vs_count) glUniform4fv(pg->vs_c, pg->vs_count, &vsc[0][0]); /* only what the shader reads */
        if (pg->ps_c >= 0 && pg->ps_count) glUniform4fv(pg->ps_c, pg->ps_count, &psc[0][0]);
        if (pg->vs_i >= 0) glUniform4iv(pg->vs_i, 16, &vsi[0][0]);
        if (pg->ps_i >= 0) glUniform4iv(pg->ps_i, 16, &psi[0][0]);
        if (pg->vs_b >= 0) glUniform1iv(pg->vs_b, 16, vsb);
        if (pg->ps_b >= 0) glUniform1iv(pg->ps_b, 16, psb);
        pg->const_version = const_version;
    }
    if (pg->vp_fix >= 0) { /* uniform values live in the program object: cache per program */
        float fx = 1.0f / st->vp.w, fy = -1.0f / st->vp.h;
        if (!(pg->uni_set & 1) || pg->vp_fx != fx || pg->vp_fy != fy) {
            glUniform4f(pg->vp_fix, fx, fy, 0, 0); /* D3D9 pixel centers: +0.5 px */
            pg->vp_fx = fx;
            pg->vp_fy = fy;
            pg->uni_set |= 1;
        }
    }
    if (pg->alpha_func >= 0) {
        GLint af = st->rs[15] ? (GLint)st->rs[25] : 0;
        if (!(pg->uni_set & 2) || pg->alpha_func_v != af) {
            glUniform1i(pg->alpha_func, af);
            pg->alpha_func_v = af;
            pg->uni_set |= 2;
        }
    }
    if (pg->alpha_ref >= 0) {
        float ar = (float)(st->rs[24] & 0xFF);
        if (!(pg->uni_set & 4) || pg->alpha_ref_v != ar) {
            glUniform1f(pg->alpha_ref, ar);
            pg->alpha_ref_v = ar;
            pg->uni_set |= 4;
        }
    }

    if (gfx_gl_drawlog) {
        extern void gfx_gl_texture_info(GfxId id, u32 *fmt, u32 *w, u32 *h, u32 *levels);
        for (int i = 0; i < 16; i++) {
            if (!(ps->info.samplers_used & (1u << i))) continue;
            u32 f = 0, w = 0, h = 0, lv = 0;
            gfx_gl_texture_info(st->tex[i], &f, &w, &h, &lv);
            const u32 *ss = st->samp[i];
            x2_log("  s%d: tex %u fmt %u %ux%u levels %u addr %u/%u border %08x filter mag %u min %u mip %u", i, st->tex[i], f, w, h,
                   lv, ss[1], ss[2], ss[4], ss[5], ss[6], ss[7]);
            /* captures also save the compressed atlases (sprite tiles, effects) */
            static GfxId dumped[4096];
            static u32 ndumped;
            if (f >= GFX_FMT_DXT1 && f <= GFX_FMT_DXT5 && ndumped < 4096) {
                bool seen = false;
                for (u32 k = 0; k < ndumped; k++) seen |= dumped[k] == st->tex[i];
                if (!seen) {
                    extern void gfx_gl_dump_texture(GfxId id);
                    dumped[ndumped++] = st->tex[i];
                    gfx_gl_dump_texture(st->tex[i]);
                }
            }
        }
        Shader *pair[2] = {vs, ps};
        for (int k = 0; k < 2; k++)
            if (pair[k]->glsl && !pair[k]->logged) {
                pair[k]->logged = true;
                x2_log("  %s shader source:\n%s", k ? "pixel" : "vertex", pair[k]->glsl);
            }
    }
    /* textures. Units the shader does not sample must not keep the render
     * target's texture bound: Mali treats that as a feedback hazard and resolves
     * it with copies on every draw (KOF XII ran at 3 fps). */
    GLuint rt_tex[4];
    for (int i = 0; i < 4; i++) rt_tex[i] = st->rt[i] ? gfx_gl_texture(st->rt[i]) : 0;
    for (int i = 0; i < 16; i++) {
        if (!(ps->info.samplers_used & (1u << i))) {
            GLuint u = unit_tex[i];
            if (u && (u == rt_tex[0] || u == rt_tex[1] || u == rt_tex[2] || u == rt_tex[3])) {
                use_unit(i);
                glBindTexture(GL_TEXTURE_2D, 0);
                unit_tex[i] = 0;
            }
            continue;
        }
        use_unit(i); /* also where a deferred upload lands */
        GLuint t = gfx_gl_texture(st->tex[i]);
        GLenum target = t ? gfx_gl_texture_target(st->tex[i]) : GL_TEXTURE_2D;
        GLuint use = t ? t : black_tex;
        if (target == GL_TEXTURE_CUBE_MAP) {
            if (!unit_cube_valid[i] || unit_cube[i] != use) {
                glBindTexture(target, use);
                unit_cube[i] = use;
                unit_cube_valid[i] = 1;
            }
        } else if (target == GL_TEXTURE_2D) {
            if (unit_tex[i] != use) {
                glBindTexture(GL_TEXTURE_2D, use);
                unit_tex[i] = use;
            }
        } else {
            glBindTexture(target, use);
        }
        GLuint s = get_sampler(st->samp[i], (var & (u32)VAR_SHADOW0 << i) != 0);
        if (!unit_samp_valid[i] || unit_samp[i] != s) {
            glBindSampler((GLuint)i, s);
            unit_samp[i] = s;
            unit_samp_valid[i] = 1;
        }
    }
    use_unit(0);

    /* vertex inputs: match VS input semantics to declaration elements */
    if (!cur_vao_ours) {
        glBindVertexArray(vao);
        cur_vao_ours = true;
    }
    u32 n = prim_count_to_verts(prim, count);
    u32 isz = st->ib_index_size ? st->ib_index_size : 2;
    s64 vlo = 0, vhi = 0;
    bool stream = false;
    if (up_verts) {
        /* recorded inline: respecify the whole scratch buffer so the driver hands out fresh
         * storage instead of waiting for queued draws; the attribute pointers stay cached */
        u32 vbytes = up_idx ? (u32)(up_idx - up_verts) : n * up_stride;
        bind_array_buffer(scratch_vbo);
        glBufferData(GL_ARRAY_BUFFER, vbytes, up_verts, GL_STREAM_DRAW);
        if (indexed) {
            bind_element_buffer(scratch_ibo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)((size_t)n * up_isz), up_idx, GL_STREAM_DRAW);
        }
    } else {
        extern bool gfx_gl_buffer_dynamic(GfxId id);
        for (u32 k = 0; k < dc->n && !stream; k++) stream = gfx_gl_buffer_dynamic(st->vb[dc->e[k].stream]);
        if (indexed && gfx_gl_buffer_dynamic(st->ib)) stream = true;
    }
    /* streaming: if any vertex stream or the index buffer is dynamic, the draw
     * reads all its data from the ring. vlo..vhi = vertices the draw touches. */
    s32 base_vertex = 0;
    u32 ring_ioff = 0;
    s64 stream_off[GFX_MAX_STREAMS];
    if (stream) {
        if (indexed) {
            u32 isize;
            const u8 *ish = gfx_gl_buffer_shadow(st->ib, &isize);
            if (!ish || (u64)(start + n) * isz > isize) return;
            u32 mn = ~0u, mx = 0;
            for (u32 i = 0; i < n; i++) {
                u32 v = isz == 4 ? ((const u32 *)ish)[start + i] : ((const u16 *)ish)[start + i];
                if (v < mn) mn = v;
                if (v > mx) mx = v;
            }
            if (!n) return;
            vlo = (s64)base + mn;
            vhi = (s64)base + mx + 1;
            base_vertex = (s32)(base - vlo); /* index i reads ring vertex (base + i - vlo) */
            ring_ioff = ring_put(1, ish + (size_t)start * isz, n * isz, isz);
            if (ring_ioff == ~0u) return;
        } else {
            vlo = start;
            vhi = (s64)start + n;
        }
        for (int s = 0; s < GFX_MAX_STREAMS; s++) stream_off[s] = -1;
    }
    u32 bgra_mask = 0;
    for (int loc = 0; loc < 16; loc++) {
        u32 bit = 1u << loc;
        if (!(vs->info.vs_in_mask & bit)) {
            if (attrib_enabled & bit) {
                glDisableVertexAttribArray((GLuint)loc);
                attrib_enabled &= ~bit;
            }
            continue;
        }
        int usage = vs->info.vs_in_usage[loc], index = vs->info.vs_in_index[loc];
        const Elem *e = NULL;
        for (u32 k = 0; k < dc->n; k++)
            if (dc->e[k].usage == usage && dc->e[k].index == index) { e = &dc->e[k]; break; }
        GLint size; GLenum type; GLboolean norm; bool bgra;
        if (!e || !attrib_format(e->type, &size, &type, &norm, &bgra)) {
            if (attrib_enabled & bit) {
                glDisableVertexAttribArray((GLuint)loc);
                attrib_enabled &= ~bit;
            }
            if (!(attrib_generic & bit)) {
                glVertexAttrib4f((GLuint)loc, 0, 0, 0, 1.0f);
                attrib_generic |= bit;
            }
            continue;
        }
        if (bgra) bgra_mask |= bit;
        u32 stride;
        uintptr_t off;
        GLuint abuf;
        if (up_verts) {
            abuf = scratch_vbo;
            stride = up_stride;
            off = e->offset;
        } else if (stream) {
            u32 s = e->stream, vsize;
            stride = st->vb_stride[s];
            const u8 *vsh = gfx_gl_buffer_shadow(st->vb[s], &vsize);
            if (!vsh || vlo < 0) {
                if (attrib_enabled & bit) {
                    glDisableVertexAttribArray((GLuint)loc);
                    attrib_enabled &= ~bit;
                }
                continue;
            }
            if (stream_off[s] < 0) { /* copy this stream's vertices once per draw */
                u64 from = st->vb_offset[s] + (u64)vlo * stride, len = (u64)(vhi - vlo) * stride;
                if (from >= vsize) {
                    if (attrib_enabled & bit) {
                        glDisableVertexAttribArray((GLuint)loc);
                        attrib_enabled &= ~bit;
                    }
                    continue;
                }
                if (from + len > vsize) len = vsize - from;
                u32 pos = ring_put(0, vsh + from, (u32)len, 16);
                if (pos == ~0u) {
                    if (attrib_enabled & bit) {
                        glDisableVertexAttribArray((GLuint)loc);
                        attrib_enabled &= ~bit;
                    }
                    continue;
                }
                stream_off[s] = pos;
            }
            abuf = ring_buf[0];
            off = (uintptr_t)stream_off[s] + e->offset;
        } else {
            GLuint b = gfx_gl_buffer(st->vb[e->stream]);
            if (!b) {
                if (attrib_enabled & bit) {
                    glDisableVertexAttribArray((GLuint)loc);
                    attrib_enabled &= ~bit;
                }
                continue;
            }
            abuf = b;
            stride = st->vb_stride[e->stream];
            off = st->vb_offset[e->stream] + e->offset + (indexed ? (uintptr_t)((s64)base * stride) : 0);
        }
        if (!(attrib_enabled & bit)) {
            glEnableVertexAttribArray((GLuint)loc);
            attrib_enabled |= bit;
        }
        AttrCache *ac = &attrib_cache[loc];
        if (!(attrib_ptr_valid & bit) || ac->buf != abuf || ac->size != size || ac->type != type || ac->norm != norm ||
            ac->stride != (GLint)stride || ac->off != off) {
            bind_array_buffer(abuf);
            glVertexAttribPointer((GLuint)loc, size, type, norm, (GLsizei)stride, (const void *)off);
            ac->buf = abuf;
            ac->size = size;
            ac->type = type;
            ac->norm = norm;
            ac->stride = (GLint)stride;
            ac->off = off;
            attrib_ptr_valid |= bit;
        }
    }
    if (pg->bgra >= 0) {
        GLint bv = (GLint)bgra_mask;
        if (!(pg->uni_set & 8) || pg->bgra_v != bv) {
            glUniform1i(pg->bgra, bv);
            pg->bgra_v = bv;
            pg->uni_set |= 8;
        }
    }

    GLenum mode = gl_prim(prim);
    if (up_verts) {
        if (indexed)
            glDrawElements(mode, (GLsizei)n, up_isz == 4 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT, 0);
        else
            glDrawArrays(mode, 0, (GLsizei)n);
    } else if (stream) {
        if (indexed) {
            bind_element_buffer(ring_buf[1]);
            glDrawElementsBaseVertex(mode, (GLsizei)n, isz == 4 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT,
                                     (const void *)(uintptr_t)ring_ioff, base_vertex);
        } else {
            glDrawArrays(mode, 0, (GLsizei)n); /* ring holds vertices from `start` on */
        }
    } else if (indexed) {
        GLuint ib = gfx_gl_buffer(st->ib);
        if (!ib) return;
        bind_element_buffer(ib);
        glDrawElements(mode, (GLsizei)n, isz == 4 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT, (const void *)(uintptr_t)(start * isz));
    } else {
        glDrawArrays(mode, (GLint)start, (GLsizei)n);
    }
    if (gfx_gl_drawlog) {
        GLenum err = glGetError();
        GLenum fbs = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        GLint cur_fbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &cur_fbo);
        x2_log("  -> gl error %x, fbo %d status %x, prog %u, verts %u", err, cur_fbo, fbs, pg->prog, n);
        u8 px[4] = {0};
        /* X2_DRAWLOG_PX=x,y[,x,y...]: the target pixels to report (up to 4) */
        static int probe[8] = {-1}, nprobe;
        if (probe[0] < 0) {
            const char *p = getenv("X2_DRAWLOG_PX");
            probe[0] = 640, probe[1] = 360, nprobe = 1;
            for (int i = 0; p && *p && i < 8; i++) {
                probe[i] = atoi(p);
                if (i & 1) nprobe = i / 2 + 1;
                p = strchr(p, ',');
                p = p ? p + 1 : NULL;
            }
        }
        for (int i = 0; i < nprobe; i++) {
            glReadPixels(probe[2 * i], probe[2 * i + 1], 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
            x2_log("  target pixel (%d,%d) = %02x %02x %02x %02x", probe[2 * i], probe[2 * i + 1], px[0], px[1], px[2],
                   px[3]);
        }
        if (st->tex[0]) {
            GLuint t = gfx_gl_texture(st->tex[0]), f;
            glGenFramebuffers(1, &f);
            glBindFramebuffer(GL_READ_FRAMEBUFFER, f);
            glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0);
            glReadPixels(640, 360, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
            x2_log("  tex0 pixel (640,360) = %02x %02x %02x %02x (status %x)", px[0], px[1], px[2], px[3],
                   glCheckFramebufferStatus(GL_READ_FRAMEBUFFER));
            glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)cur_fbo);
            glDeleteFramebuffers(1, &f);
        }
        x2_log("  vsc0-7: %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g",
               vsc[0][0], vsc[0][1], vsc[0][2], vsc[0][3], vsc[1][0], vsc[1][1], vsc[1][2], vsc[1][3], vsc[2][0], vsc[2][1],
               vsc[2][2], vsc[2][3], vsc[3][0], vsc[3][1], vsc[3][2], vsc[3][3], vsc[4][0], vsc[4][1], vsc[4][2], vsc[4][3],
               vsc[5][0], vsc[5][1], vsc[5][2], vsc[5][3], vsc[6][0], vsc[6][1], vsc[6][2], vsc[6][3], vsc[7][0], vsc[7][1],
               vsc[7][2], vsc[7][3]);
        if (st->vb[0] || up_verts) {
            u32 sz = 0;
            const u8 *sh = up_verts; /* DrawPrimitiveUP: the game's own vertices, from the first */
            if (up_verts)
                sz = n * up_stride;
            else
                sh = gfx_gl_buffer_shadow(st->vb[0], &sz);
            if (sh && sz >= 64) {
                const float *f = (const float *)sh;
                if (!up_verts)
                    x2_log("  vb0: %g %g %g %g | %g %g %g %g | %g %g %g %g | %g %g %g %g", f[0], f[1], f[2], f[3], f[4],
                           f[5], f[6], f[7], f[8], f[9], f[10], f[11], f[12], f[13], f[14], f[15]);
                /* X2_DRAWLOG_VERTS=<n>: the first n vertices, each 32-bit word as float and hex */
                static int nv = -1;
                if (nv < 0) nv = getenv("X2_DRAWLOG_VERTS") ? atoi(getenv("X2_DRAWLOG_VERTS")) : 0;
                u32 stride = up_verts ? up_stride : st->vb_stride[0], words = stride / 4 < 8 ? stride / 4 : 8;
                if (up_verts) start = 0;
                for (u32 v = 0; stride && v < (u32)nv && (size_t)(start + v + 1) * stride <= sz; v++) {
                    char line[400];
                    int o = snprintf(line, sizeof line, "  v%u:", v);
                    for (u32 w = 0; w < words && o < (int)sizeof line - 40; w++) {
                        u32 bits;
                        memcpy(&bits, sh + (size_t)(start + v) * stride + w * 4, 4);
                        float fv;
                        memcpy(&fv, &bits, 4);
                        o += snprintf(line + o, sizeof line - (size_t)o, " %g(%08x)", fv, bits);
                    }
                    x2_log("%s", line);
                }
            }
        }
        if (dc) for (u32 k = 0; k < dc->n; k++)
            x2_log("  decl[%u]: stream %u off %u type %u usage %u/%u", k, dc->e[k].stream, dc->e[k].offset, dc->e[k].type,
                   dc->e[k].usage, dc->e[k].index);
        for (int l = 0; l < 16; l++)
            if (vs->info.vs_in_mask & (1u << l))
                x2_log("  vs input v%d: usage %d/%d", l, vs->info.vs_in_usage[l], vs->info.vs_in_index[l]);
    }
}

/* program cache folder <base>/typex2-shaders/<game> (created); X2_SHADER_CACHE=0
 * turns the cache off, X2_SHADER_CACHE=<dir> overrides the base */
void gfx_gl_set_cache_dir(const char *base, const char *game) {
    const char *e = getenv("X2_SHADER_CACHE");
    if (e && !strcmp(e, "0")) return;
    if (e && *e) base = e;
    if (!base || !*base) return;
    char dir[512];
    snprintf(dir, sizeof dir, "%s/typex2-shaders/%s", base, game);
    for (char *p = dir + 1; *p; p++)
        if (*p == '/') {
            *p = 0;
            x2_mkdir(dir);
            *p = '/';
        }
    x2_mkdir(dir);
    snprintf(gfx_gl_cache_dir, sizeof gfx_gl_cache_dir, "%s", dir);
    x2_log("gfx: program cache in %s", dir);
}

/* libretro Reset (gfx_gl_release): the draw side's GL objects go; the context stays */
void gfx_gl_draw_release(void) {
    for (u32 i = 0; i < MAX_IDS; i++) {
        if (shaders[i]) gfx_gl_shader_destroy(i);
        if (decls[i]) free(decls[i]), decls[i] = NULL;
    }
    for (u32 b = 0; b < PROG_BUCKETS; b++)
        while (progs[b]) {
            Prog *p = progs[b];
            progs[b] = p->next;
            if (p->prog) glDeleteProgram(p->prog);
            free(p);
        }
    for (u32 i = 0; i < nsamplers; i++) glDeleteSamplers(1, &samplers[i].s);
    nsamplers = 0;
    for (int r = 0; r < 2; r++)
        if (ring_buf[r]) glDeleteBuffers(1, &ring_buf[r]), ring_buf[r] = 0;
    if (vao) glDeleteVertexArrays(1, &vao), vao = 0;
    if (scratch_vbo) glDeleteBuffers(1, &scratch_vbo), scratch_vbo = 0;
    if (scratch_ibo) glDeleteBuffers(1, &scratch_ibo), scratch_ibo = 0;
    if (black_tex) glDeleteTextures(1, &black_tex), black_tex = 0;
    draw_inited = false;
    gfx_gl_draw_reset();
    if (copy_prog) glDeleteProgram(copy_prog), copy_prog = 0;
    if (copy_vao) glDeleteVertexArrays(1, &copy_vao), copy_vao = 0;
    if (copy_samp[0]) glDeleteSamplers(2, copy_samp), copy_samp[0] = copy_samp[1] = 0;
}
