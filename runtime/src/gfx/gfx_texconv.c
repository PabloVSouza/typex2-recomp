/* Texture data conversions shared by the backends: DXT (S3TC) decoding for GPUs
 * without it, and D3D's 16-bit colour formats expanded to BGRA8. */
#include <stdlib.h>
#include <string.h>

#include "gfx_cmd.h"

static void rgb565(u16 c, u8 *o) {
    o[0] = (u8)((c >> 11 & 31) * 255 / 31);
    o[1] = (u8)((c >> 5 & 63) * 255 / 63);
    o[2] = (u8)((c & 31) * 255 / 31);
}

/* one 4x4 colour block (DXT1 layout); dxt1 enables the 3-colour + transparent mode */
static void dxt_color_block(const u8 *b, bool dxt1, u8 out[16][4]) {
    u16 c0 = (u16)(b[0] | b[1] << 8), c1 = (u16)(b[2] | b[3] << 8);
    u8 pal[4][4];
    rgb565(c0, pal[0]);
    rgb565(c1, pal[1]);
    pal[0][3] = pal[1][3] = pal[2][3] = pal[3][3] = 255;
    for (int k = 0; k < 3; k++) {
        if (c0 > c1 || !dxt1) {
            pal[2][k] = (u8)((2 * pal[0][k] + pal[1][k]) / 3);
            pal[3][k] = (u8)((pal[0][k] + 2 * pal[1][k]) / 3);
        } else {
            pal[2][k] = (u8)((pal[0][k] + pal[1][k]) / 2);
            pal[3][k] = 0;
        }
    }
    if (dxt1 && c0 <= c1) pal[3][3] = 0;
    u32 bits = (u32)b[4] | (u32)b[5] << 8 | (u32)b[6] << 16 | (u32)b[7] << 24;
    for (int i = 0; i < 16; i++) memcpy(out[i], pal[bits >> (2 * i) & 3], 4);
}

/* decode w x h texels of packed block rows into RGBA8 */
u8 *gfx_dxt_decode(u32 fmt, const u8 *src, u32 w, u32 h) {
    u32 bw = (w + 3) / 4, bh = (h + 3) / 4, bb = fmt == GFX_FMT_DXT1 ? 8 : 16;
    u8 *out = malloc((size_t)w * h * 4);
    for (u32 by = 0; by < bh; by++)
        for (u32 bx = 0; bx < bw; bx++) {
            const u8 *b = src + ((size_t)by * bw + bx) * bb;
            u8 px[16][4];
            dxt_color_block(fmt == GFX_FMT_DXT1 ? b : b + 8, fmt == GFX_FMT_DXT1, px);
            if (fmt == GFX_FMT_DXT3) {
                for (int i = 0; i < 16; i++) px[i][3] = (u8)((b[i / 2] >> (4 * (i & 1)) & 15) * 17);
            } else if (fmt == GFX_FMT_DXT5) {
                u8 a[8] = {b[0], b[1]};
                for (int k = 2; k < 8; k++)
                    a[k] = a[0] > a[1] ? (u8)(((8 - k) * a[0] + (k - 1) * a[1]) / 7)
                           : k < 6     ? (u8)(((6 - k) * a[0] + (k - 1) * a[1]) / 5)
                                       : (k == 6 ? 0 : 255);
                u64 ab = 0;
                for (int k = 0; k < 6; k++) ab |= (u64)b[2 + k] << (8 * k);
                for (int i = 0; i < 16; i++) px[i][3] = a[ab >> (3 * i) & 7];
            }
            for (int i = 0; i < 16; i++) {
                u32 x = bx * 4 + (u32)(i & 3), y = by * 4 + (u32)(i >> 2);
                if (x < w && y < h) memcpy(out + ((size_t)y * w + x) * 4, px[i], 4);
            }
        }
    return out;
}

void gfx_expand16(u32 f, const u8 *src, u32 pitch, u32 w, u32 h, u8 *dst) {
    for (u32 y = 0; y < h; y++) {
        const u16 *s = (const u16 *)(src + (size_t)y * pitch);
        u8 *d = dst + (size_t)y * w * 4;
        for (u32 x = 0; x < w; x++, d += 4) {
            u16 c = s[x];
            u32 r, g, b, a;
            if (f == GFX_FMT_B5G6R5) {
                r = (c >> 11 & 31) * 255 / 31;
                g = (c >> 5 & 63) * 255 / 63;
                b = (c & 31) * 255 / 31;
                a = 255;
            } else if (f == GFX_FMT_BGR5A1) {
                r = (c >> 10 & 31) * 255 / 31;
                g = (c >> 5 & 31) * 255 / 31;
                b = (c & 31) * 255 / 31;
                a = c >> 15 ? 255 : 0;
            } else {
                r = (c >> 8 & 15) * 17;
                g = (c >> 4 & 15) * 17;
                b = (c & 15) * 17;
                a = (c >> 12 & 15) * 17;
            }
            d[0] = (u8)b;
            d[1] = (u8)g;
            d[2] = (u8)r;
            d[3] = (u8)a;
        }
    }
}
bool gfx_dxt1_has_alpha(const u8 *b, u32 bytes) {
    for (u32 o = 0; o + 8 <= bytes; o += 8) {
        u32 c0 = b[o] | b[o + 1] << 8, c1 = b[o + 2] | b[o + 3] << 8;
        if (c0 > c1) continue;
        u32 idx = b[o + 4] | b[o + 5] << 8 | b[o + 6] << 16 | (u32)b[o + 7] << 24;
        for (int i = 0; i < 16; i++)
            if ((idx >> (2 * i) & 3) == 3) return true;
    }
    return false;
}
u8 *gfx_rgba_to_565(u8 *rgba, u32 n) { /* in place: the result fits the first half */
    u16 *o = (u16 *)rgba;
    for (u32 i = 0; i < n; i++) {
        const u8 *p = rgba + i * 4;
        o[i] = (u16)((p[0] * 31 + 127) / 255 << 11 | (p[1] * 63 + 127) / 255 << 5 | (p[2] * 31 + 127) / 255);
    }
    return rgba;
}

static u16 to_rgb565(u8 r, u8 g, u8 b) {
    return (u16)(((r * 31 + 127) / 255) << 11 | ((g * 63 + 127) / 255) << 5 | ((b * 31 + 127) / 255));
}

static void dxt_encode_color_block(const u8 px[16][4], bool dxt1, u8 *b) {
    bool has_alpha = false;
    u8 lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0};
    for (int i = 0; i < 16; i++) {
        if (dxt1 && px[i][3] < 128) {
            has_alpha = true;
            continue;
        }
        for (int k = 0; k < 3; k++) {
            if (px[i][k] < lo[k]) lo[k] = px[i][k];
            if (px[i][k] > hi[k]) hi[k] = px[i][k];
        }
    }
    if (lo[0] > hi[0]) { /* all transparent */
        lo[0] = lo[1] = lo[2] = 0;
    } else {
        /* the endpoints are the box's corners along the colours' main direction: a channel falling while
         * the widest one rises (red to green) takes its corners the other way round, or the line goes
         * through grey */
        int m = 0, sum[3] = {0, 0, 0}, n = 0;
        for (int k = 1; k < 3; k++)
            if (hi[k] - lo[k] > hi[m] - lo[m]) m = k;
        for (int i = 0; i < 16; i++)
            if (!(dxt1 && px[i][3] < 128)) {
                for (int k = 0; k < 3; k++) sum[k] += px[i][k];
                n++;
            }
        for (int k = 0; k < 3; k++) {
            if (k == m) continue;
            long cov = 0;
            for (int i = 0; i < 16; i++)
                if (!(dxt1 && px[i][3] < 128)) cov += (long)(px[i][m] * n - sum[m]) * (px[i][k] * n - sum[k]);
            if (cov < 0) {
                u8 t = lo[k];
                lo[k] = hi[k];
                hi[k] = t;
            }
        }
    }
    u16 c0 = to_rgb565(hi[0], hi[1], hi[2]), c1 = to_rgb565(lo[0], lo[1], lo[2]);
    if (has_alpha) {
        if (c0 > c1) {
            u16 t = c0;
            c0 = c1;
            c1 = t;
        } /* c0 <= c1 selects 3-colour + alpha mode */
    } else {
        if (c0 < c1) {
            u16 t = c0;
            c0 = c1;
            c1 = t;
        } /* c0 > c1 selects 4-colour opaque mode */
        else if (c0 == c1 && c0 > 0)
            c1--; /* keep c0 > c1 so decoders don't treat it as transparent */
    }
    u8 pal[4][4];
    rgb565(c0, pal[0]);
    rgb565(c1, pal[1]);
    int n = has_alpha ? 3 : 4;
    for (int k = 0; k < 3; k++) {
        if (has_alpha) {
            pal[2][k] = (u8)((pal[0][k] + pal[1][k]) / 2);
        } else {
            pal[2][k] = (u8)((2 * pal[0][k] + pal[1][k]) / 3);
            pal[3][k] = (u8)((pal[0][k] + 2 * pal[1][k]) / 3);
        }
    }
    u32 bits = 0;
    for (int i = 0; i < 16; i++) {
        u32 idx = 0;
        if (has_alpha && px[i][3] < 128) {
            idx = 3;
        } else {
            u32 best = 0xffffffffu;
            for (int j = 0; j < n; j++) {
                int dr = (int)px[i][0] - pal[j][0], dg = (int)px[i][1] - pal[j][1], db = (int)px[i][2] - pal[j][2];
                u32 d = (u32)(dr * dr + dg * dg + db * db);
                if (d < best) {
                    best = d;
                    idx = (u32)j;
                }
            }
        }
        bits |= idx << (2 * i);
    }
    b[0] = (u8)c0;
    b[1] = (u8)(c0 >> 8);
    b[2] = (u8)c1;
    b[3] = (u8)(c1 >> 8);
    b[4] = (u8)bits;
    b[5] = (u8)(bits >> 8);
    b[6] = (u8)(bits >> 16);
    b[7] = (u8)(bits >> 24);
}

static void dxt_encode_alpha5_block(const u8 px[16][4], u8 *b) {
    u8 a0 = 0, a1 = 255;
    for (int i = 0; i < 16; i++) {
        if (px[i][3] > a0) a0 = px[i][3];
        if (px[i][3] < a1) a1 = px[i][3];
    }
    u8 a[8] = {a0, a1};
    for (int k = 2; k < 8; k++)
        a[k] = a0 > a1 ? (u8)(((8 - k) * a0 + (k - 1) * a1) / 7)
               : k < 6 ? (u8)(((6 - k) * a0 + (k - 1) * a1) / 5)
                       : (k == 6 ? 0 : 255);
    u64 ab = 0;
    for (int i = 0; i < 16; i++) {
        u32 best = 256, idx = 0;
        for (int j = 0; j < 8; j++) {
            u32 d = (u32)(px[i][3] > a[j] ? px[i][3] - a[j] : a[j] - px[i][3]);
            if (d < best) {
                best = d;
                idx = (u32)j;
            }
        }
        ab |= (u64)idx << (3 * i);
    }
    b[0] = a0;
    b[1] = a1;
    for (int k = 0; k < 6; k++) b[2 + k] = (u8)(ab >> (8 * k));
}

/* encode w x h RGBA8 pixels into DXT1/3/5 blocks with row stride `pitch` */
void gfx_dxt_encode(u32 fmt, const u8 *rgba, u32 w, u32 h, u8 *dst, u32 pitch) {
    u32 bw = (w + 3) / 4, bh = (h + 3) / 4, bb = fmt == GFX_FMT_DXT1 ? 8 : 16;
    for (u32 by = 0; by < bh; by++)
        for (u32 bx = 0; bx < bw; bx++) {
            u8 px[16][4];
            for (int i = 0; i < 16; i++) {
                u32 x = bx * 4 + (u32)(i & 3), y = by * 4 + (u32)(i >> 2);
                if (x >= w) x = w - 1;
                if (y >= h) y = h - 1;
                memcpy(px[i], rgba + ((size_t)y * w + x) * 4, 4);
            }
            u8 *b = dst + (size_t)by * pitch + (size_t)bx * bb;
            if (fmt == GFX_FMT_DXT3) {
                memset(b, 0, 8);
                for (int i = 0; i < 16; i++) b[i / 2] |= (u8)(((px[i][3] + 8) / 17) << (4 * (i & 1)));
            } else if (fmt == GFX_FMT_DXT5) {
                dxt_encode_alpha5_block(px, b);
            }
            dxt_encode_color_block(px, fmt == GFX_FMT_DXT1, fmt == GFX_FMT_DXT1 ? b : b + 8);
        }
}
