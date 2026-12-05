/* compiler: ee-gcc2.96-nogcse-as2004 */
#include "spr.h"
typedef unsigned long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef u64 u64_a4 __attribute__((aligned(4)));

/* A 12-byte (x, y, z) point with no alignment: x and y read as one doubleword. */
struct Vec3In { u64 xy; u32 z; } __attribute__((packed));
/* Four integers read back from a VU0 register. */
union VuOut { struct { u64_a4 xy; u32 z; } s; int i[4]; };

/* Scratchpad state at 0x70002000. */
struct Spr { char pad0[7]; u8 interlace; char pad8[0x26C - 8]; u16 offsetX; u16 offsetY; };

/* One VU0/MMI instruction each (config/asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "r"(hi), "r"(lo))
#define VU_QMTC2_VF1(v) __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(v))
#define VU_MULAX_24_1() __asm__ volatile("vmulax.xyzw ACC, $vf24, $vf1x")
#define VU_MADDAY_25_1() __asm__ volatile("vmadday.xyzw ACC, $vf25, $vf1y")
#define VU_MADDAZ_26_1() __asm__ volatile("vmaddaz.xyzw ACC, $vf26, $vf1z")
#define VU_MADDW_1_27() __asm__ volatile("vmaddw.xyzw $vf1, $vf27, $vf0w")
#define VU_DIV_Q_1W() __asm__ volatile("vdiv Q, $vf0w, $vf1w")
#define VU_MINI_1_22() __asm__ volatile("vmini.xyzw $vf1, $vf1, $vf22")
#define VU_WAITQ() __asm__ volatile("vwaitq")
#define VU_MULQ_1() __asm__ volatile("vmulq.xyzw $vf1, $vf1, Q")
#define VU_MULAW_21() __asm__ volatile("vmulaw.xyzw ACC, $vf21, $vf0w")
#define VU_MADD_1_20() __asm__ volatile("vmadd.xyzw $vf1, $vf1, $vf20")
#define VU_FTOI4_1() __asm__ volatile("vftoi4.xyzw $vf1, $vf1")
#define VU_QMFC2_VF1(d) __asm__ volatile("qmfc2.ni %0, $vf1" : "=r"(d))
#define VU_PCPYUD(d, s) __asm__("pcpyud %0, %1, %1" : "=r"(d) : "r"(s))
#define VU_USD(m, r) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(r))
#define VU_USW(m, r) __asm__ volatile("usw %1, %0" : "=m"(m) : "r"(r))

extern "C" void func_0049E3E0(void);

union Out { float f; u16 h; };

extern "C" void func_0049E2D8(Vec3In *in, Out *out) {
    union VuOut v;
    u128 q;
    u64 lo;
    u32 hi;
    float div;

    func_0049E3E0();
    Spr *spr = (Spr *)spr_base();
    VU_NOP();
    VU_PCPYLD(q, in->z, in->xy);
    VU_QMTC2_VF1(q);
    VU_MULAX_24_1();
    VU_MADDAY_25_1();
    VU_MADDAZ_26_1();
    VU_MADDW_1_27();
    VU_DIV_Q_1W();
    VU_MINI_1_22();
    VU_WAITQ();
    VU_MULQ_1();
    VU_MULAW_21();
    VU_MADD_1_20();
    VU_FTOI4_1();
    do {
        VU_QMFC2_VF1(lo);
        VU_PCPYUD(hi, lo);
        VU_USD(v.s.xy, lo);
        VU_USW(v.s.z, hi);
    } while (0);
    int il = spr->interlace;
    div = 8.0f;
    if (il == 0)
        div = 16.0f;
    out[0].f = (float)(v.i[0] - spr->offsetX) * 0.0625f;
    out[1].f = (float)(v.i[1] - spr->offsetY) / div;
    out[2].f = (float)v.i[2];
}
