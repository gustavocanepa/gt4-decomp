/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
/* Fills the rectangle (x0, y0)-(x1, y1) with the colour at 0xC20 as untextured GS sprites, split
 * at 64-pixel column boundaries. The x edges may come in either order; y is scaled by 8 instead of
 * 16 when the byte at offset 7 is set. Pending registers are flushed first, then the packet goes at
 * the scratchpad cursor: DMA header, GIF A+D tag, RGBAQ (1), PRIM (0) and an XYZF3/XYZF2 (0xC, 4)
 * corner pair per column. func_004A6140 is the single-sprite version. Field names are provisional. */
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, value, registerValue) do { \
    Quad *q = (dst); u64 data = (value); u64 reg = (registerValue); \
    q->reg = reg; *(u64 *)q = data; \
} while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)
struct Spr {
    char p0[0x4A]; unsigned short flags4A; char p4C[0x1F8 - 0x4C];
    int cur; char p1FC[0x248 - 0x1FC]; u32 u248; char p24C[0x26C - 0x24C];
    unsigned short x26C; unsigned short y26E; char p270[0x288 - 0x270];
    int offX; int offY; char p290[0xC20 - 0x290]; u32 uC20;
};
extern "C" void func_0049FE28() throw();
extern "C" void func_004A6290(int x0, int y0, int x1, int y1) {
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
        int size = (n * 2 + 5) * 16;
        s->cur = s->cur + size + 0x10;
    }
    Quad *tag = (Quad *)(p + 4);
    SET64(tag, (n * 2 + 4) | 0x8000 | 0x1000000000000000ULL, 0xE);
    Quad *out = tag + 1;
    SET32(out++, s->uC20, 0x3f800000, 1);
    SET64(out++, (s->flags4A | 6) & 0xffef, 0);
    int shift = (((unsigned char *)s)[7] != 0) ? 3 : 4;
    y0 <<= shift;
    y1 <<= shift;
    u32 y = s->y26E + s->offY * 16;
    u32 x = s->x26C + s->offX * 16;
    u32 top = (y + y0) << 16 | x;
    u32 bottom = (y + y1) << 16 | x;
    u32 z = s->u248;
    while (n--) {
        u32 next = (x0 + 0x400) & ~0x3F0;
        SET32(out++, top + x0, z, 0xC);
        SET32(out++, bottom + next, z, 4);
        x0 = next;
    }
    SET32(out++, top + x0, z, 0xC);
    SET32(out++, bottom + x1, z, 4);
}
