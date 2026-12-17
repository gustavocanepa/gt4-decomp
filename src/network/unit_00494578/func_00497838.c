/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Appends a VIF/DMA chain to the scratchpad work area (spr_base()) for a header's entries: for each entry a DMA ref
 * tag (qwc and address) whose VIF half sets ITOP 0x2DF and kicks the previous batch with MSCAL (NOP for the first),
 * then for the first two entries an extra packet with the address, colour and the x/y/z floats written as raw bits;
 * the scratchpad state is refreshed through func_0049E548 / func_0049E5F8 as needed. A closing cnt tag issues the
 * last MSCAL. vif_tail() writes the two VIF words of a tag. */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct Spr {
    unsigned char flag; char p1[2]; unsigned char mode;
    char p4[0x10]; int count; char p18[0x40 - 0x18]; u32 color;
    char p44[0x1D8 - 0x44]; u64 bits; char p1E0[0x1F8 - 0x1E0];
    u32 *cursor; char p1FC[0x1020 - 0x1FC]; int c1020; int c1024; int c1028;
} Spr;
typedef struct Entry { u32 addr; u16 size; u16 tex; } Entry;
typedef struct Hdr { char p0[0xA]; u16 n; u16 a; u16 b; Entry e[1]; } Hdr;
typedef struct Tex { char p0[0x18]; void *h; } Tex;
typedef struct Ctx { char p0[0x28]; Tex *tex[1]; } Ctx;
void func_004A72C0(void *, u32);
void func_0049E480(void *);
void func_0049E548(void *, int, float);
void func_0049E5F8(void *, int);
void func_0049CC48(void *);
static __inline__ u32 fbits(float f) { return *(u32 *)&f; }
static __inline__ void vif_tail(u32 *tag, u32 code, int mscal)
{
    tag[2] = code;
    tag[3] = mscal ? (mscal | 0x14000000) : 0;
}
void func_00497838(Ctx *ctx, Hdr *hdr, u32 addr, u32 col, float x, float y, float z) {
    Spr *s = (Spr *)spr_base();
    int n;
    u32 i;
    int prev;
    u32 *p;
    if (s->color != 0xC0C0C0C0) func_004A72C0(s, 0xC0C0C0C0);
    if (s->flag) func_0049E480(s);
    n = s->count;
    if (n == 0) return;
    n += 0x3C;
    s->c1020 += hdr->a;
    s->c1024 += hdr->b;
    s->c1028 += hdr->n;
    prev = 0;
    i = 0;
    while (i < hdr->n) {
        if (hdr->e[i].tex) {
            Tex *t = ctx->tex[hdr->e[i].tex];
            if (t) func_0049CC48(t->h);
        }
        p = s->cursor;
        p[0] = hdr->e[i].size | 0x30000000;
        p[1] = hdr->e[i].addr & 0x0FFFFFFF;
        vif_tail(p, 0x040002DF, prev);
        s->cursor = p + 4;
        prev = n;
        if (i < 2) {
            p += 4; /* past the ref tag just written */
            p[0] = 0x30000001; p[1] = addr & 0x0FFFFFFF; p[2] = 0; p[3] = 0x6E04C0CB;
            p[4] = 0x10000001; p[5] = 0; p[6] = 0x6001C0CA; p[7] = col;
            p[8] = 0x6801C0C9; p[9] = fbits(x); p[10] = fbits(y); p[11] = fbits(z);
            s->cursor = p + 12;
        }
        if (!s->mode) {
            func_0049E548(s, 0xC1, 0.0f);
            prev--;
            s->mode = 1;
        }
        if (s->bits & 0x3FF00001FFFULL) {
            func_0049E5F8(s, 0xD9);
            prev -= 5;
        }
        i++;
    }
    if (prev) {
        p = s->cursor;
        p[0] = 0x10000000;
        p[1] = 0;
        vif_tail(p, 0x040002DF, prev);
        s->cursor = p + 4;
    }
}
