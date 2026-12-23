/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 47 of 195 instructions differ. Not part of the build.
 * D132 (ruling accepted): bx = s->x26C read after by and z (order of independent field reads): 49 -> 47. */
/* D104/D105: policy-clean form (ruling D104): SET64/SET32 as inline set64/set32 functions, no gt alias, the DMA header in the inline reserve(s, qwc) helper shared with the 0049B850 near miss, the byte at +7 as a halfHeight field. */
/* Builds a triangle-strip REGLIST packet in the scratchpad (spr_base()): a VIF/DMA header, an A+D giftag whose NLOOP
 * is 1 or 2 (with an RGBAQ of Q = 1.0 only when no colour array is given), PRIM, then a REGLIST tag with XYZ3 entries;
 * at vertex 2 the cursor is realigned to 16 bytes and a second tag switches to XYZ2 with EOP for the remaining n - 2
 * vertices. Every tag goes through set64 and one post-incremented packet cursor, which gives the original's
 * cursor copies. (func_00453A58 declares this with its own pointer types.) */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
struct Spr {
    char p0[7]; unsigned char halfHeight; char p8[0x4A - 8]; unsigned short flags4A; char p4C[0x1F8 - 0x4C];
    char *cur; char p1FC[0x248 - 0x1FC]; u32 u248; char p24C[0x26C - 0x24C];
    unsigned short x26C; unsigned short y26E; char p270[0x288 - 0x270];
    int offX; int offY; char p290[0xC20 - 0x290]; u32 uC20; u32 uC24;
};
extern "C" void func_0049FE28() throw();
static inline void set64(Quad *q, u64 data, u64 reg) { *(u64 *)q = data; q->reg = reg; }
static inline void set32(Quad *q, u32 low, u32 high, u64 reg) { q->w0 = low; q->w4 = high; q->reg = reg; }

static inline u32 *reserve(Spr *s, int qwc) {
    u32 *p = (u32 *)s->cur;
    if (qwc) {
        p[0] = qwc | 0x10000000;
        p[2] = 0x11000000;
        p[3] = qwc | 0x50000000;
        p[1] = 0;
        s->cur += qwc * 16 + 16;
    }
    return p;
}

extern "C" void func_0049B540(int n, float *xy, float *uv, u32 *col) {
    Spr *s = (Spr *)spr_base();
    u64 regs = 0;
    float sy = s->halfHeight ? 8.0f : 16.0f;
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
    int size = (nreg * n + 1) / 2 + 4 + (col == 0);
    float ox = (float)s->offX * 16.0f;
    float oy = (float)s->offY * 16.0f;
    unsigned short by = s->y26E;
    u32 z = s->u248;
    unsigned short bx = s->x26C;
    u32 *p = reserve(s, size);
    Quad *pk = (Quad *)p + 1;
    set64(pk++, col ? 0x1000000000000001ULL : 0x1000000000000002ULL, 0xE);
    if (!col) {
        set32(pk++, uv ? s->uC24 : s->uC20, 0x3f800000, 1);
    }
    set64(pk++, prim, 0);
    set64(pk++, ((u64)nreg << 60) | 0x0400000000000002ULL, regs);
    char *o = (char *)pk;
    for (int i = 0; i < n; i++) {
        if (i == 2) {
            pk = (Quad *)(((u32)o + 15) & ~15);
            set64(pk++, (u64)((n - 2) | 0x8000) | ((u64)nreg << 60) | 0x0400000000000000ULL, regs2);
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
        float x = xy[0];
        float y = xy[1];
        xy += 2;
        ((u32 *)o)[1] = z;
        ((u32 *)o)[0] = (unsigned short)(bx + (int)(ox + x * 16.0f)) | (by + (int)(oy + y * sy)) << 16;
        o += 8;
    }
}
