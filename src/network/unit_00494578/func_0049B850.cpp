/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Builds a triangle-strip REGLIST packet like func_0049B540, with three-component positions (z clamped to 0xFFFFFF)
 * and the fog byte from the scratchpad state ORed into each vertex. Written in the same style as func_0049B540
 * (uniform SET64 macro, one post-incremented packet cursor); 'size' is computed after the fog load. */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)
struct Spr {
    char p0[0x4A]; unsigned short flags4A; char p4C[0x1F8 - 0x4C];
    char *cur; char p1FC[0x248 - 0x1FC]; u32 u248; char p24C[0x26C - 0x24C];
    unsigned short x26C; unsigned short y26E; char p270[0x288 - 0x270];
    int offX; int offY; char p290[0xC20 - 0x290]; u32 uC20; u32 uC24;
};
extern "C" void func_0049FE28() throw();
extern "C" void func_0049B850(int n, float *xyz, float *uv, u32 *col) {
    Spr *s = (Spr *)spr_base();
    u64 regs = 0;
    float sy;
    if (((unsigned char *)s)[7] != 0) sy = 8.0f; else sy = 16.0f;
    func_0049FE28();
    u64 prim = (unsigned short)(s->flags4A | 0xD);
    int nreg = 0;
    if (uv) {
        prim |= 0x110;
        regs |= 3;
        nreg = 1;
    }
    if (col) {
        regs |= 1 << (nreg * 4);
        nreg++;
    }
    u64 regs2 = (4 << (nreg * 4)) | regs;
    regs = (0xC << (nreg * 4)) | regs;
    nreg++;
    float ox = (float)s->offX * 16.0f;
    float oy = (float)s->offY * 16.0f;
    unsigned short bx = s->x26C;
    unsigned short by = s->y26E;
    u32 fog = s->u248 & 0xFF000000;
    int size = (nreg * n + 1) / 2 + 4 + (col == 0);
    u32 *p = (u32 *)s->cur;
    if (size) {
        p[0] = size | 0x10000000;
        p[2] = 0x11000000;
        p[3] = size | 0x50000000;
        p[1] = 0;
        s->cur += size * 16 + 16;
    }
    Quad *gt = (Quad *)p + 1;
    Quad *pk = gt;
    SET64(pk++, col ? 0x1000000000000001ULL : 0x1000000000000002ULL, 0xE);
    if (!col) {
        SET32(pk++, uv ? s->uC24 : s->uC20, 0x3f800000, 1);
    }
    SET64(pk++, prim, 0);
    SET64(pk++, ((u64)nreg << 60) | 0x0400000000000002ULL, regs);
    char *o = (char *)pk;
    for (int i = 0; i < n; i++) {
        if (i == 2) {
            pk = (Quad *)(((u32)o + 15) & ~15);
            SET64(pk++, (u64)((n - 2) | 0x8000) | ((u64)nreg << 60) | 0x0400000000000000ULL, regs2);
            o = (char *)pk;
        }
        if (uv) {
            int v = (int)(uv[1] * 16.0f);
            int u = (int)(uv[0] * 16.0f);
            uv += 2;
            *(long *)o = u | (v << 16);
            o += 8;
        }
        if (col) {
            ((u32 *)o)[0] = *col++;
            ((u32 *)o)[1] = 0x3f800000;
            o += 8;
        }
        float x = xyz[0];
        float y = xyz[1];
        ((u32 *)o)[0] = (unsigned short)(bx + (int)(ox + x * 16.0f)) | (by + (int)(oy + y * sy)) << 16;
        int z = (int)((1.0f - xyz[2]) * 16777215.0f);
        xyz += 3;
        if (z < 0) z = 0;
        if (z > 0xFFFFFF) z = 0xFFFFFF;
        ((u32 *)o)[1] = z | fog;
        o += 8;
    }
}
