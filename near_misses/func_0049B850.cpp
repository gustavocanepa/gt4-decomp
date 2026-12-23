/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 8 of 215 instructions differ. Not part of the build. */
/* D87: the do { } while (0) wrapper(s) here change the code: as a plain block, plain statements or an
 * inline function the draft is 26 of 215 (the rules count that figure). */
#include "spr.h"

typedef unsigned long u64;

struct State {
    char pad0[7];
    unsigned char halfHeight;
    char pad8[0x42];
    unsigned short primFlags;
    char pad4C[0x1AC];
    unsigned *cursor;
    char pad1FC[0x4C];
    unsigned fogColor;
    char pad24C[0x20];
    unsigned short originX;
    unsigned short originY;
    char pad270[0x18];
    int offsetX;
    int offsetY;
    char pad290[0x990];
    int texPlain;
    int texMapped;
};

extern "C" void func_0049FE28();

static inline unsigned *reserve(State *s, int qwc) {
    unsigned *p = s->cursor;
    if (qwc) {
        p[0] = qwc | 0x10000000;
        p[2] = 0x11000000;
        p[3] = qwc | 0x50000000;
        p[1] = 0;
        s->cursor = (unsigned *)((char *)s->cursor + qwc * 16 + 16);
    }
    return p;
}

/* Draws a triangle strip of screen-space vertices (x, y, z), optionally textured (uv) and
   coloured (rgba), as a GS packet appended to the display list. */
extern "C" void func_0049B850(int count, float *pos, float *uv, int *rgba) {
    State *s = (State *)spr_base();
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
        regs = (1 << (nreg * 4)) | regs;
        nreg++;
    }
    int shift = nreg * 4;
    nreg++;
    float baseX = (float)s->offsetX * 16.0f;
    float baseY = (float)s->offsetY * 16.0f;
    u64 regsFirst = (4 << shift) | regs;
    regs = (0xC << shift) | regs;
    int originX = s->originX;
    int originY = s->originY;
    unsigned fog = s->fogColor & 0xFF000000;

    unsigned *p = reserve(s, (nreg * count + 1) / 2 + 4 + (rgba == 0));
    unsigned *w = p + 4;
    {
        u64 *t = (u64 *)w;
        w += 4;
        do {
            t[0] = rgba ? 0x1000000000000001 : 0x1000000000000002;
            t[1] = 0xE;
        } while (0);
    }
    if (!rgba) {
        u64 *t = (u64 *)w;
        w += 4;
        ((int *)t)[0] = uv ? s->texMapped : s->texPlain;
        ((int *)t)[1] = 0x3F800000;
        t[1] = 1;
    }
    {
        u64 *t = (u64 *)w;
        w += 4;
        t[0] = prim;
        t[1] = 0;
    }
    u64 nregBits;
    do {
        u64 *t = (u64 *)w;
        w += 4;
        nregBits = (u64)nreg << 60;
        t[0] = nregBits | 0x0400000000000002;
        t[1] = regs;
    } while (0);

    for (int i = 0; i < count; i++) {
        if (i == 2) {
            w = (unsigned *)(((unsigned)w + 15) & ~15);
            do {
                u64 *t = (u64 *)w;
                w += 4;
                t[0] = (count - 2) | 0x8000 | nregBits | 0x0400000000000000;
                t[1] = regsFirst;
            } while (0);
        }
        if (uv) {
            *(u64 *)w = (int)(uv[0] * 16.0f) | ((int)(uv[1] * 16.0f) << 16);
            uv += 2;
            w += 2;
        }
        if (rgba) {
            w[0] = *rgba++;
            w[1] = 0x3F800000;
            w += 2;
        }
        w[0] = ((originX + (int)(baseX + pos[0] * 16.0f)) & 0xFFFF) |
               ((originY + (int)(baseY + pos[1] * scaleY)) << 16);
        int z = (int)((1.0f - pos[2]) * 16777215.0f);
        if (z < 0)
            z = 0;
        if (z > 0xFFFFFF)
            z = 0xFFFFFF;
        w[1] = z | fog;
        w += 2;
        pos += 3;
    }
}
