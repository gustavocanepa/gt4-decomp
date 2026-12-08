/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Inferred: appends a VU1 job to the scratchpad packet at s->cur: the GS drawing environment
 * (as func_004A9ED8, with FRAME_1 at the work buffer and the given SCISSOR_2), a DMA cnt tag with a
 * VIF UNPACK header, a parameter block, and a GIF packet built with the Packet helpers (TEX0_1 and
 * CLAMP_1 through A+D, REGLIST runs of UV/XYZ3 sprite pairs, and three FRAME_2 + TEX0_2 runs whose
 * CBP steps through the work buffer's pages), then a VIF MSCAL 0x7D4 qword. The parameter block
 * holds the scissor's page count, the qword indices the VU program patches and the GS addresses of
 * the output and the three source buffers. The ninth argument is not read. */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
/* The same, also returning the address after the quad (the new packet end). */
#define SET64_END(dst, val, addr, next) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; (next) = (char *)(q + 1); } while (0)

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

/* Appends the GS drawing environment (as func_004A9ED8) with FRAME_1 at fbp and SCISSOR_2. */
static inline void put_draw_env(u32 fbp, u64 scissor2) {
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    p[0] = 0x10000014;
    p[1] = 0;
    p[2] = 0x06008000;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0x13000000;
    p[7] = 0x51000013;
    SET64((Quad *)(p + 8), 0x1000000000008012ULL, 0xE);
    SET64((Quad *)(p + 12), 0x0FFF00000FFF0000ULL, 0x40);
    SET64((Quad *)(p + 16), scissor2, 0x41);
    SET64((Quad *)(p + 20), (u64)(fbp & 0x1FF) | 0xFFFFFF00010000ULL, 0x4C);
    SET64((Quad *)(p + 24), 0x0000800000008000ULL, 0x18);
    SET64((Quad *)(p + 28), 0x3F8000000000ULL, 0x19);
    SET64((Quad *)(p + 32), 0x8000000068ULL, 0x42);
    SET64((Quad *)(p + 36), 1, 0x1A);
    SET64((Quad *)(p + 40), 0, 9);
    SET64((Quad *)(p + 44), 1, 0x14);
    SET64((Quad *)(p + 48), 1, 0x15);
    SET64((Quad *)(p + 52), 0x31002, 0x47);
    SET64((Quad *)(p + 56), 0x31002, 0x48);
    SET64((Quad *)(p + 60), 0x101000000ULL, 0x4E);
    SET64((Quad *)(p + 64), 0x101000000ULL, 0x4F);
    SET64((Quad *)(p + 68), 0, 0x49);
    SET64((Quad *)(p + 72), 0, 0x4A);
    SET64((Quad *)(p + 76), 0, 0x4B);
    char *end;
    SET64_END((Quad *)(p + 80), 0x80000000ULL, 1, end);
    s->cur = end;
}

extern "C" void func_004A9470(u32 out_addr, u32 src1, u32 src2, u32 src3, u32 work, u32 clut_base,
                              u32 tex_base, u64 scissor, int mode) {
    Spr *s = (Spr *)spr_base();
    out_addr >>= 6;
    src1 >>= 11;
    src2 >>= 11;
    src3 >>= 11;
    work >>= 11;
    clut_base >>= 6;
    tex_base >>= 6;
    put_draw_env(work, scissor);
    u32 *hdr = (u32 *)s->cur;
    u32 *param = hdr + 4;
    Packet pk;
    func_004A8FB0(&pk, (int)(hdr + 28));
    u64 tex0_clut = ((u64)clut_base << 37) | 0xA000000E40000000ULL;
    u64 tex0_page = (u64)tex_base | 0xA000000D4D304000ULL;
    func_004A9060(&pk, 0x116);
    int tex0_tag = func_004A9108(&pk, 6, tex0_clut);
    func_004A9108(&pk, 8, 0);
    func_004A90A8(&pk, 4, 0x53D3, 0x20);
    int i;
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pk, uv, xy + 0x80008000);
        func_004A9170(&pk, uv + 0x04000080, xy + 0x81008080);
        func_004A9170(&pk, uv + 0x00100000, xy + 0x80008080);
        func_004A9170(&pk, uv + 0x04100080, xy + 0x81008100);
    }
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pk, uv + 0x80, xy + 0x82008000);
        func_004A9170(&pk, uv + 0x04000100, xy + 0x83008080);
        func_004A9170(&pk, uv + 0x00100080, xy + 0x82008080);
        func_004A9170(&pk, uv + 0x04100100, xy + 0x83008100);
    }
    func_004A9020(&pk);
    func_004A9108(&pk, 8, 0x3F73);
    func_004A90A8(&pk, 4, 0x53D3, 0x10);
    for (i = 0; i < 8; i++) {
        u32 xy = ((i >> 2) << 24) | ((i & 3) << 8);
        u32 uv = i << 8;
        func_004A9170(&pk, uv + 0x00200040, xy + 0x84008000);
        func_004A9170(&pk, uv + 0x042000C0, xy + 0x85008080);
        func_004A9170(&pk, uv + 0x00300040, xy + 0x84008080);
        func_004A9170(&pk, uv + 0x043000C0, xy + 0x85008100);
    }
    func_004A9060(&pk, 0x316);
    int frame0_tag = func_004A9108(&pk, 0x4D, 0x00FFFFFF00000000ULL);
    func_004A90A8(&pk, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int block = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        u32 y = i << 7;
        func_004A9170(&pk, tex0_page | ((u64)((work << 5) + block * 4) << 37), 0);
        func_004A9170(&pk, 0, y + 0x3F800000);
        func_004A9170(&pk, 0x02000080, y + 0x41800080);
    }
    func_004A9060(&pk, 0x316);
    int frame1_tag = func_004A9108(&pk, 0x4D, 0x00FFFFFF00000000ULL);
    func_004A90A8(&pk, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int block = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        u32 y = i << 7;
        func_004A9170(&pk, tex0_page | ((u64)(((work + 1) << 5) + block * 4) << 37), 0);
        func_004A9170(&pk, 0, y + 0x3F800000);
        func_004A9170(&pk, 0x02000080, y + 0x41800080);
    }
    func_004A9060(&pk, 0x316);
    int frame2_tag = func_004A9108(&pk, 0x4D, 0x00FFFFFF00000000ULL);
    func_004A90A8(&pk, 6, 0x53D3F7, 8);
    for (i = 0; i < 8; i++) {
        int block = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        u32 y = i << 7;
        func_004A9170(&pk, tex0_page | ((u64)(((work + 2) << 5) + block * 4) << 37), 0);
        func_004A9170(&pk, 0, y + 0x3F800000);
        func_004A9170(&pk, 0x02000080, y + 0x41800080);
    }
    func_004A90F0(&pk);

    /* VIF: MSCAL 0x7D4, FLUSH, NOP, MSKPATH3 off. */
    u32 *end = (u32 *)func_004A91B8(&pk);
    s->cur = (char *)end;
    end[0] = 0x150007D4;
    end[1] = 0x11000000;
    end[3] = 0x06000000;
    end[2] = 0;

    /* Scissor rectangle in 64 x 32 pages. */
    u64 y0 = (scissor >> 32) & 0xFFF;
    u64 x1 = (scissor >> 16) & 0xFFF;
    u64 x0 = scissor & 0xFFF;
    u64 y1 = (scissor >> 48) & 0xFFF;
    int pages_w = (x1 >> 6) - (x0 >> 6) + 1;
    int pages_h = (y1 >> 5) - (y0 >> 5) + 1;
    int pages = pages_w * pages_h;
    s->cur = (char *)(end + 4);

    /* DMA cnt tag over the job, VIF UNPACK V4-32 of the parameters and the GIF packet to 0xC000. */
    hdr[0] = (((char *)end - (char *)hdr) / 16) | 0x10000000;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = ((pk.fC + pk.total + 6) << 16) | 0x6C00C000;
    param[0] = 6;
    param[1] = pk.fC + 6;
    param[2] = (pk.total + 1) / 2;
    param[10] = pages - 1;
    param[3] = pages & 1;
    param[8] = out_addr | 0xA9308000;
    param[9] = 0xA0000000;
    param[12] = src1 | 0x40000000;
    param[13] = 0x34800000;
    param[16] = src2 | 0x40000000;
    param[17] = 0x34800000;
    param[20] = src3 | 0x40000000;
    param[21] = 0x34800000;
    param[4] = tex0_tag;
    param[5] = frame0_tag;
    param[6] = frame2_tag;
    param[7] = frame1_tag;
    s->flags |= 0x003007DF07DFULL;
}
