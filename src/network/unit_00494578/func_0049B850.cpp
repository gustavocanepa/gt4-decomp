/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Appends a gouraud triangle fan of screen-space vertices to the packet at s->cursor, optionally
 * textured (uv, in texels) and coloured (rgba, one word per vertex). The packet is a DMA/VIF header,
 * an A+D giftag with PRIM (and one RGBAQ from the context when rgba is null), then REGLIST data: the
 * first two vertices go to XYZF3 (no drawing kick), and from vertex 2 a second tag, aligned to a
 * quadword, sends the rest to XYZF2. x and y are converted to 1/16 pixel around the context's
 * offset; y is halved when halfHeight is set. z is written inverted, as (1 - z) scaled to 24 bits
 * and clamped, with the fog byte of s->depthFog above it. */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;

struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)
/* One 64-bit REGLIST entry. */
struct Reg { u32 lo; u32 hi; };
struct Spr {
    char p0[7];
    unsigned char halfHeight;
    char p8[0x4A - 8];
    unsigned short primFlags;
    char p4C[0x1F8 - 0x4C];
    char *cursor;
    char p1FC[0x248 - 0x1FC];
    u32 depthFog;
    char p24C[0x26C - 0x24C];
    unsigned short originX;
    unsigned short originY;
    char p270[0x288 - 0x270];
    int offsetX;
    int offsetY;
    char p290[0xC20 - 0x290];
    u32 colorPlain;
    u32 colorTextured;
};

extern "C" void func_0049FE28();

/* Writes the DMA/VIF header for `size` quadwords and returns the address after it. */
static inline Quad *beginPacket(Spr *s, int size) {
    u32 *p = (u32 *)s->cursor;
    if (size) {
        p[0] = size | 0x10000000;
        p[2] = 0x11000000;
        p[3] = size | 0x50000000;
        p[1] = 0;
        s->cursor += size * 16 + 16;
    }
    return (Quad *)(p + 4);
}

extern "C" void func_0049B850(int count, float *pos, float *uv, u32 *rgba) {
    Spr *s = (Spr *)spr_base();
    u64 regs = 0;
    float scaleY = s->halfHeight ? 8.0f : 16.0f;
    func_0049FE28();

    u64 prim = (unsigned short)(s->primFlags | 0xD);
    int nreg = 0;
    if (uv) {
        prim |= 0x110;
        regs |= 3;
        nreg = 1;
    }
    if (rgba) {
        regs |= 1 << (nreg * 4);
        nreg++;
    }
    u64 regsKick = (4 << (nreg * 4)) | regs;
    regs = (0xC << (nreg * 4)) | regs;
    nreg++;
    float baseX = (float)s->offsetX * 16.0f;
    float baseY = (float)s->offsetY * 16.0f;
    unsigned short originX = s->originX;
    unsigned short originY = s->originY;
    u32 fog = s->depthFog & 0xFF000000;

    Quad *packet = beginPacket(s, (nreg * count + 1) / 2 + 4 + (rgba == 0));
    SET64(packet++, rgba ? 0x1000000000000001ULL : 0x1000000000000002ULL, 0xE);
    if (!rgba) {
        SET32(packet++, uv ? s->colorTextured : s->colorPlain, 0x3F800000, 1);
    }
    SET64(packet++, prim, 0);
    SET64(packet++, ((u64)nreg << 60) | 0x0400000000000002ULL, regs);

    Reg *out = (Reg *)packet;
    for (int i = 0; i < count; i++) {
        if (i == 2) {
            packet = (Quad *)(((u32)out + 15) & ~15);
            SET64(packet++, (u64)((count - 2) | 0x8000) | ((u64)nreg << 60) | 0x0400000000000000ULL, regsKick);
            out = (Reg *)packet;
        }
        if (uv) {
            int u = (int)(uv[0] * 16.0f);
            int v = (int)(uv[1] * 16.0f);
            uv += 2;
            *(u64 *)out = u | (v << 16);
            out++;
        }
        if (rgba) {
            out->lo = *rgba++;
            out->hi = 0x3F800000;
            out++;
        }
        out->lo = (unsigned short)(originX + (int)(baseX + pos[0] * 16.0f)) | (originY + (int)(baseY + pos[1] * scaleY)) << 16;
        int z = (int)((1.0f - pos[2]) * 16777215.0f);
        if (z < 0) z = 0;
        if (z > 0xFFFFFF) z = 0xFFFFFF;
        out->hi = z | fog;
        out++;
        pos += 3;
    }
}
