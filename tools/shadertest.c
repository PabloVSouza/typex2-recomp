/* shadertest: translate a collection of D3D shaders offline.
 *
 *   shadertest <glsl|essl|msl|vk|spv> <tok dir> <out dir>
 *   shadertest spvfile <vs|ps> <glsl file> <out base>
 *
 * <tok dir> holds shaders saved by a game run with X2_SHADER_DUMP=<dir>
 * (<hash>.vs.tok / <hash>.ps.tok: D3D9 tokens, or x2's HLSL blob). Each is
 * translated and written to <out dir>/<hash>.<vs|ps>.<ext>; comparing two out
 * dirs shows what a translator change did to every shader of every game.
 * msl (macOS): every result is also compiled by the Metal compiler, pixel
 * shaders with and without the alpha test.
 * The tokens are game data: keep them out of the repository. */
#include <dirent.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../runtime/src/gfx/glsl_spv.h"
#include "../runtime/src/gfx/sm3_glsl.h"

#ifdef __APPLE__
bool shadertest_metal_compile(const char *src, bool atest, char *err, size_t errlen);
#endif

static bool is_hlsl(const uint32_t *tok, uint32_t n) { return n > 3 && (tok[1] & 0xFFFF) == 0xFFFE && tok[2] == 0x4C484258u; }

/* spv: the Vulkan GLSL compiled by glsl_spv.c with the defines gfx_vk.c's module_for() adds, each variant written as
 * <base>.<v>.glsl (its source, for glslangValidator) and <base>.<v>.spv (for spirv-val) */
static bool spv_one(const char *src, const char *defs, bool pixel, const char *base, int v, const char *name) {
    const char *nl = strchr(src, '\n');
    size_t at = nl ? (size_t)(nl - src) + 1 : 0, n = strlen(src), dl = strlen(defs);
    char *s = malloc(n + dl + 1);
    memcpy(s, src, at);
    memcpy(s + at, defs, dl);
    memcpy(s + at + dl, src + at, n - at + 1);
    uint32_t *words;
    size_t nw;
    char err[512], path[1100];
    bool ok = glsl_spv(s, pixel, &words, &nw, err, sizeof err);
    if (!ok) fprintf(stderr, "%s (variant %d): %s\n", name, v, err);
    snprintf(path, sizeof path, "%s.%d.%s", base, v, pixel ? "frag" : "vert");
    FILE *f = fopen(path, "wb");
    if (f) {
        fputs(s, f);
        fclose(f);
    }
    snprintf(path, sizeof path, "%s.%d.spv", base, v);
    if (ok && (f = fopen(path, "wb"))) {
        fwrite(words, 4, nw, f);
        fclose(f);
    }
    free(words);
    free(s);
    return ok;
}
static bool spv_variants(const char *src, bool pixel, const char *base, const char *name) {
    static const char *const ps[] = {"", "#define X2_MEDIUMP 1\n", "#define X2_ATEST 1\n#define X2_MEDIUMP 1\n"};
    bool ok = true;
    if (pixel) {
        for (int v = 0; v < 3; v++) ok &= spv_one(src, ps[v], true, base, v, name);
        char sh[2048] = "#define X2_ATEST 1\n#define X2_MEDIUMP 1\n";
        for (int i = 0; i < 16; i++) snprintf(sh + strlen(sh), sizeof sh - strlen(sh), "#define X2_SHADOW%d 1\n", i);
        if (strstr(src, "X2_SHADOW")) ok &= spv_one(src, sh, true, base, 3, name);
    } else {
        ok &= spv_one(src, "", false, base, 0, name);
        for (int t = 1; t <= 2; t++) {
            char vt[1024] = "";
            for (int r = 0; r < 16; r++)
                snprintf(vt + strlen(vt), sizeof vt - strlen(vt), "#define X2_VT%d %s\n", r,
                         t == 1 ? "ivec4" : "uvec4");
            ok &= spv_one(src, vt, false, base, t, name);
        }
    }
    return ok;
}

int main(int argc, char **argv) {
    ShTarget target;
    bool spv = false;
    if (argc == 5 && !strcmp(argv[1], "spvfile")) { /* spvfile <vs|ps> <glsl file> <out base>: one source */
        FILE *f = fopen(argv[3], "rb");
        if (!f) {
            perror(argv[3]);
            return 1;
        }
        static char src[1 << 20];
        src[fread(src, 1, sizeof src - 1, f)] = 0;
        fclose(f);
        return spv_one(src, "", !strcmp(argv[2], "ps"), argv[4], 0, argv[3]) ? 0 : 1;
    }
    if (argc == 4 && !strcmp(argv[1], "spv")) {
        target = SH_VKGLSL;
        spv = true;
    } else if (argc == 4 && !strcmp(argv[1], "glsl"))
        target = SH_GLSL;
    else if (argc == 4 && !strcmp(argv[1], "essl")) target = SH_ESSL;
    else if (argc == 4 && !strcmp(argv[1], "msl")) target = SH_MSL;
    else if (argc == 4 && !strcmp(argv[1], "vk"))
        target = SH_VKGLSL;
    else {
        fprintf(stderr, "usage: shadertest <glsl|essl|msl|vk|spv> <tok dir> <out dir>\n"
                        "       shadertest spvfile <vs|ps> <glsl file> <out base>\n");
        return 2;
    }
    DIR *d = opendir(argv[2]);
    if (!d) {
        perror(argv[2]);
        return 1;
    }
    int total = 0, incomplete = 0, rejected = 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        size_t len = strlen(e->d_name);
        if (len < 8 || strcmp(e->d_name + len - 4, ".tok")) continue;
        char path[1024];
        snprintf(path, sizeof path, "%s/%s", argv[2], e->d_name);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        uint32_t *tok = malloc((size_t)size + 4);
        size_t got = fread(tok, 1, (size_t)size, f);
        fclose(f);
        uint32_t n = (uint32_t)(got / 4);
        bool pixel = strstr(e->d_name, ".ps.") != NULL;
        total++;
        char *out = NULL, err[512] = "";
        Sm3Info info;
        memset(&info, 0, sizeof info);
        bool ok;
        if (is_hlsl(tok, n)) {
            ok = hlsl_translate((const char *)&tok[11], (const char *)&tok[3], pixel, target, &out, &info, err,
                                sizeof err);
        } else {
            ok = sm3_translate(tok, n, target, &out, &info, err, sizeof err);
        }
        if (!ok) {
            incomplete++;
            fprintf(stderr, "%s: %s\n", e->d_name, err);
        }
#ifdef __APPLE__
        if (target == SH_MSL && out) {
            for (int atest = 0; atest <= (pixel ? 1 : 0); atest++) {
                if (!shadertest_metal_compile(out, atest, err, sizeof err)) {
                    rejected++;
                    fprintf(stderr, "%s%s: Metal: %s\n", e->d_name, atest ? " (X2_ATEST)" : "", err);
                    break;
                }
            }
        }
#endif
        if (spv && out) {
            snprintf(path, sizeof path, "%s/%.*s", argv[3], (int)(len - 4), e->d_name);
            if (!spv_variants(out, pixel, path, e->d_name)) rejected++;
        }
        snprintf(path, sizeof path, "%s/%.*s.%s", argv[3], (int)(len - 4), e->d_name, spv ? "vk" : argv[1]);
        if (out && (f = fopen(path, "wb"))) {
            fputs(out, f);
            fclose(f);
        }
        free(out);
        free(tok);
    }
    closedir(d);
    printf("%d shaders, %d incomplete%s", total, incomplete, target == SH_MSL || spv ? "" : "\n");
    if (spv) printf(", %d with a variant glsl_spv rejected\n", rejected);
    if (target == SH_MSL) printf(", %d rejected by Metal\n", rejected);
    return incomplete || rejected ? 1 : 0;
}
