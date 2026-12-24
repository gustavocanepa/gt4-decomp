/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 602 of 585 instructions differ at true length. Not part of the build.
 * D317: VIF words and the param block are stored in address order and param[3] uses pages_w
 * (the earlier form stored them non-sequentially and recomputed pages_w: 603). */
/* Natural form: the GS register writes as an inline function (plain-brace macros compile the same).
 * It matches with the writes as statement macros wrapped in do { } while (0): each wrapper's loop
 * notes bound a scheduling region, and with them sched1 keeps retail's order in the long straight
 * block. There is no evidence the original spelled the packet macros that way (discussion #99,
 * PR #132 review), so the draft stays in this form. See attempts.jsonl and gcc296-codegen-map.md. */
/* Inferred: appends a VU1 job to the scratchpad packet at s->cur: the GS drawing environment (FRAME_1
 * and FRAME_2 at fbp1/fbp2 with width fbw, the given SCISSOR_2), a DMA cnt tag with a VIF UNPACK header,
 * a parameter block, and a GIF packet built with the Packet helpers: three runs of 8 sprite quads
 * (colours rgba1, rgba2, rgba3, TEX0 with the CLUT at clut_base) and 8 TEX0 copies of the fbp1 pages
 * from tex_base, then a VIF MSCAL 0x7AA qword. The parameter block holds the scissor rectangle in
 * 64 x 32 pixel pages, whether its page counts are even, the GS address of the output at out_addr,
 * and the qword indices the VU program patches. Sibling of func_004A9470. */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Quad { u32 w0; u32 w4; u64 reg; };
/* Stores a GS register write (data, register address) as one qword. */
static inline void SET64(Quad *q, u64 data, u64 reg) { *(u64 *)q = data; q->reg = reg; }
/* The same, returning the address after the qword (the new packet end). */
static inline char *SET64_END(Quad *q, u64 data, u64 reg) { *(u64 *)q = data; q->reg = reg; return (char *)(q + 1); }

struct Spr { char p0[0x1D8]; u64 flags; char p1e0[0x18]; char *cur; };
struct Packet { int f0; u128 *ptr; int count; int fC; int total; };

extern "C" void func_004A8FB0(Packet *, int);
extern "C" void func_004A9020(Packet *);
extern "C" void func_004A9060(Packet *, int);
extern "C" void func_004A90A8(Packet *, int, u64, int);
extern "C" void func_004A90F0(Packet *);
extern "C" int func_004A9108(Packet *, u64, u64);
extern "C" int func_004A9170(Packet *, u64, u64);
extern "C" int func_004A91B8(Packet *);

static inline u64 leadingSigns(u64 x) { u64 r; __asm__("plzcw %0, %1" : "=r"(r) : "r"(x)); return r; }

/* The bits of the float x * 2^-92 for a positive x below 2^31. */
static inline u64 floatBits(u64 x) {
    s64 sh = (leadingSigns(x) & 0x1F) - 7;
    return ((0x3A - sh) << 23) | ((x << sh) & 0x7FFFFF);
}

/* Appends the GS drawing environment: FRAME_1/FRAME_2 at fbp1/fbp2 with width fbw, SCISSOR_2. */
static inline void put_draw_env(u32 fbw, u32 fbp1, u32 fbp2, u64 scissor2) {
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    p[0] = 0x10000012;
    p[1] = 0;
    p[2] = 0x06008000;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0x13000000;
    p[7] = 0x51000011;
    SET64((Quad *)(p + 8), 0x1000000000008010ULL, 0xE);
    SET64((Quad *)(p + 12), 0x0FFF00000FFF0000ULL, 0x40);
    SET64((Quad *)(p + 16), scissor2, 0x41);
    SET64((Quad *)(p + 20), (u64)(fbw << 16) | 0xFF00000000000000ULL | (fbp1 & 0x1FF), 0x4C);
    SET64((Quad *)(p + 24), (u64)(fbw << 16) | 0xFF00000001000000ULL | (fbp2 & 0x1FF), 0x4D);
    SET64((Quad *)(p + 28), 0x0000800000008000ULL, 0x18);
    SET64((Quad *)(p + 32), 0x3F8000000000ULL, 0x19);
    SET64((Quad *)(p + 36), 0x8000000068ULL, 0x42);
    SET64((Quad *)(p + 40), 1, 0x1A);
    SET64((Quad *)(p + 44), 0, 9);
    SET64((Quad *)(p + 48), 1, 0x14);
    SET64((Quad *)(p + 52), 1, 0x15);
    SET64((Quad *)(p + 56), 0x31002, 0x47);
    SET64((Quad *)(p + 60), 0x31002, 0x48);
    SET64((Quad *)(p + 64), 0x100000000ULL, 0x4E);
    SET64((Quad *)(p + 68), 0x100000000ULL, 0x4F);
    char *end;
    end = SET64_END((Quad *)(p + 72), 0, 0x49);
    s->cur = end;
}

extern "C" void func_004A81A8(u32 out_addr, u32 fbp2, u32 fbw, u32 fbp1, u32 clut_base, u32 tex_base,
                              u64 scissor, u32 rgba1, u32 rgba3, u32 rgba2) {
    Spr *s = (Spr *)spr_base();
    out_addr >>= 11;
    fbp2 >>= 11;
    fbp1 >>= 11;
    clut_base >>= 6;
    tex_base >>= 6;
    put_draw_env(fbw, fbp1, fbp2, scissor);
    u32 *hdr = (u32 *)s->cur;
    u32 *param = hdr + 4;
    Packet pk;
    func_004A8FB0(&pk, (int)(hdr + 28));
    u64 tex0_clut = ((u64)clut_base << 37) | 0xA000000580000000ULL;
    func_004A9060(&pk, 0x116);
    int tex0_tag = func_004A9108(&pk, 6, tex0_clut);
    func_004A9108(&pk, 1, rgba1);
    func_004A9108(&pk, 8, 0);
    func_004A90A8(&pk, 8, 0xFFFFFFFF53D353D3ULL, 8);
    s64 i;
    for (i = 0; i < 8; i++) {
        s64 col = i & 3;
        s64 row = i >> 2;
        u64 xy = (row << 24) + (col << 8);
        u64 uv = i << 8;
        func_004A9170(&pk, uv, xy + 0x80008000ULL);
        func_004A9170(&pk, uv + 0x04000080, xy + 0x81008080ULL);
        func_004A9170(&pk, uv + 0x00100000, xy + 0x80008080ULL);
        func_004A9170(&pk, uv + 0x04100080, xy + 0x81008100ULL);
    }
    func_004A9060(&pk, 0x156);
    func_004A9108(&pk, 1, rgba2);
    func_004A90A8(&pk, 8, 0xFFFFFFFF53D353D3ULL, 8);
    for (i = 0; i < 8; i++) {
        s64 col = i & 3;
        s64 row = i >> 2;
        u64 xy = (row << 24) + (col << 8);
        u64 uv = i << 8;
        func_004A9170(&pk, uv + 0x80, xy + 0x80008000ULL);
        func_004A9170(&pk, uv + 0x04000100, xy + 0x81008080ULL);
        func_004A9170(&pk, uv + 0x00100080, xy + 0x80008080ULL);
        func_004A9170(&pk, uv + 0x04100100, xy + 0x81008100ULL);
    }
    func_004A9060(&pk, 0x156);
    func_004A9108(&pk, 1, rgba3);
    func_004A9108(&pk, 8, 0x3F73);
    func_004A90A8(&pk, 8, 0xFFFFFFFF53D353D3ULL, 8);
    for (i = 0; i < 8; i++) {
        s64 col = i & 3;
        s64 row = i >> 2;
        u64 xy = (row << 24) + (col << 8);
        u64 uv = i << 8;
        func_004A9170(&pk, uv + 0x00200040, xy + 0x80008000ULL);
        func_004A9170(&pk, uv + 0x042000C0, xy + 0x81008080ULL);
        func_004A9170(&pk, uv + 0x00300040, xy + 0x80008080ULL);
        func_004A9170(&pk, uv + 0x043000C0, xy + 0x81008100ULL);
    }
    func_004A90A8(&pk, 6, 0xFFFFFFFFFF53D307ULL, 8);
    int copy_start = pk.total;
    for (i = 0; i < 8; i++) {
        s64 block = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        func_004A9170(&pk, (((u64)(fbp1 << 5) + block * 4) << 37) | tex_base | 0xA000000D4D304000ULL, 0x316);
        func_004A9170(&pk, 0, 0);
        func_004A9170(&pk, 0x02000080, 0);
    }
    func_004A90F0(&pk);

    /* VIF: MSCAL 0x7AA, FLUSH, NOP, MSKPATH3 off. */
    u32 *vif = (u32 *)func_004A91B8(&pk);
    s->cur = (char *)vif;
    vif[0] = 0x150007AA;
    vif[1] = 0x11000000;
    vif[2] = 0;
    vif[3] = 0x06000000;

    /* Scissor rectangle in 12.4 fixed point and in 64 x 32 pages. */
    s64 y0 = ((scissor >> 32) & 0xFFF) << 4;
    s64 page_y = y0 >> 9;
    s64 y0_page = y0 & 0xFE00;
    s64 x0 = (scissor & 0xFFF) << 4;
    s64 page_x = x0 >> 10;
    s64 x0_page = x0 & 0xFC00;
    u64 x1 = (scissor >> 16) & 0xFFF;
    u64 y1 = (scissor >> 48) & 0xFFF;
    u64 page_y1 = y1 >> 5;
    int pages_w = (x1 >> 6) - page_x;
    s->cur = (char *)(vif + 4);

    hdr[0] = (((char *)vif - (char *)hdr) / 16) | 0x10000000;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = ((pk.total + 6) << 16) | 0x6C00C000;
    int pages_h = page_y1 - page_y;
    param[1] = pk.fC + 6;
    param[2] = (pk.total + 1) / 2;
    param[3] = !(pages_w & 1) && !(pages_h & 1);
    param[4] = tex0_tag;
    param[5] = copy_start;
    param[8] = (int)(((out_addr + page_x + page_y * 10) << 5) + 0x9D308000);
    param[9] = 0x94000000;
    param[10] = (int)(floatBits((u32)((fbw - pages_w - 1) << 5)) | (s64)(int)0x80000000);
    param[14] = pages_w;
    param[15] = pages_h;
    param[18] = (int)(((y0_page + 0x3F80) << 16) | x0_page);
    param[19] = (int)(y0_page + 0x3780) << 16;
    param[22] = (int)(((y0_page + 0x4180) << 16) | (x0_page + 0x80));
    param[23] = (int)(y0_page + 0x3980) << 16;
    s->flags |= 0x3107FB07FBULL;
}
