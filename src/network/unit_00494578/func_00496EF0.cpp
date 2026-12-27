/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
#include "spr.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef u64 u64_a4 __attribute__((aligned(4)));

/* A 12-byte (x, y, z) point, 4-byte aligned: x and y read as one doubleword. */
struct Vec3In { u64_a4 xy; u32 z; };
/* A VU0 register stored to memory. */
union VuOut { u128 q; float f[4]; int i[4]; };

/* Scratchpad state at 0x70002000. */
struct Spr {
    char pad0[7];
    u8 interlace;
    char pad8[0x248 - 8];
    u32 fogZ;               /* fog << 24 | z, as 004A6140 passes it on in its vertex data */
    char pad24C[0x26C - 0x24C];
    u16 offsetX;
    u16 offsetY;
};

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
#define VU_SQC2(n, m) __asm__ volatile("sqc2 $vf" #n ", %0" : "=m"(m))

extern "C" void func_0049E3E0(void);

/* Projects a point to the screen: x and y to *sx and *sy, the packed depth word to the scratchpad.
 * Returns the depth after the perspective divide. */
extern "C" float func_00496EF0(Vec3In *in, float *sx, float *sy) {
    Spr *spr = (Spr *)spr_base();
    VuOut proj;
    VuOut fix;
    u128 v;
    float div = 8.0f;

    if (spr->interlace == 0)
        div = 16.0f;
    func_0049E3E0();
    VU_NOP();
    VU_PCPYLD(v, in->z, in->xy);
    VU_QMTC2_VF1(v);
    VU_MULAX_24_1();
    VU_MADDAY_25_1();
    VU_MADDAZ_26_1();
    VU_MADDW_1_27();
    VU_DIV_Q_1W();
    VU_MINI_1_22();
    VU_WAITQ();
    VU_MULQ_1();
    VU_SQC2(1, proj.q);
    float depth = proj.f[2];
    VU_MULAW_21();
    VU_MADD_1_20();
    VU_FTOI4_1();
    VU_SQC2(1, fix.q);
    *sx = (float)(fix.i[0] - spr->offsetX) * 0.0625f;
    *sy = (float)(fix.i[1] - spr->offsetY) / div;
    fix.i[2] >>= 4;
    fix.i[3] >>= 4;
    spr->fogZ = (u32)fix.i[3] << 24 | fix.i[2];
    return depth;
}
