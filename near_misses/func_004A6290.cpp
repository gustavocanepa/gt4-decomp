/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 12 of 130 instructions differ. Not part of the build.
 * D87: the do { } while (0) wrapper(s) here change the code: as a plain block, plain statements or an
 * inline function the draft is 97 of 130 (the rules count that figure).
 *
 * Scratchpad GIF packet for a strip copy, the strip version of the matched func_004A6140 (same Spr
 * struct and SET32/SET64 macros): x0/x1 swapped into order, one pair of quads per 64-pixel column
 * plus a closing pair, with a DMA header when the quad count is non-zero. Retail details: the tag
 * constant is written (n * 2 + 4) | 0x8000 | 1 << 60, the closing quad stores its register word
 * first, a is built before b and w is shifted before h, and the p + 12 quad pointer is declared
 * before the p + 16 cursor with the flag value as a u64 local between them.
 * Left: in the DMA header the qwc value and the 0x50000000 constant take v1/a0 the other way round
 * (9 rows; all 120 orders of the header statements were tried earlier), and retail stores the zero
 * register word of the p + 12 quad before the flag ori/andi (3 rows; explicit stores give 43). */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); Quad *q = (dst); q->reg = reg; *(u64 *)q = data; } while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)
struct Spr {
    char p0[0x4A]; unsigned short flags4A; char p4C[0x1F8 - 0x4C];
    char *cur; char p1FC[0x248 - 0x1FC]; u32 u248; char p24C[0x26C - 0x24C];
    unsigned short x26C; unsigned short y26E; char p270[0x288 - 0x270];
    int offX; int offY; char p290[0xC20 - 0x290]; u32 uC20;
};
extern "C" void func_0049FE28() throw();
extern "C" void func_004A6290(int x0, int w, int x1, int h) {
    func_0049FE28();
    if (x1 < x0) { int t = x0; x0 = x1; x1 = t; }
    int n = ((x1 - 1) >> 6) - (x0 >> 6);
    x1 <<= 4;
    x0 <<= 4;
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    if (n * 2 + 5 != 0) {
        p[0] = (n * 2 + 5) | 0x10000000;
        p[2] = 0x11000000;
        p[3] = (n * 2 + 5) | 0x50000000;
        p[1] = 0;
        s->cur += n * 32 + 0x60;
    }
    Quad *t = (Quad *)(p + 4);
    SET64(t, (n * 2 + 4) | 0x8000 | 0x1000000000000000ULL, 0xE);
    SET32((Quad *)(p + 8), s->uC20, 0x3f800000, 1);
    Quad *m = (Quad *)(p + 12);
    u64 fl = (s->flags4A | 6) & 0xffef;
    Quad *o = (Quad *)(p + 16);
    SET64(m, fl, 0);
    int shift = (((unsigned char *)s)[7] != 0) ? 3 : 4;
    w <<= shift;
    h <<= shift;
    u32 y = s->y26E + s->offY * 16;
    u32 lx = s->x26C + s->offX * 16;
    u32 a = (y + w) << 16 | lx;
    u32 b = (y + h) << 16 | lx;
    u32 g = s->u248;
    while (n--) {
        u32 nx = (x0 + 0x400) & ~0x3F0;
        SET32(o++, a + x0, g, 0xC);
        SET32(o++, b + nx, g, 4);
        x0 = nx;
    }
    Quad *e = o++;
    e->reg = 0xC;
    e->w0 = a + x0;
    e->w4 = g;
    SET32(e + 1, b + x1, g, 4);
}
