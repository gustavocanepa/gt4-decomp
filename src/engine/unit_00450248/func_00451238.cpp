/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
#include "vu_macros.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0/MMI instruction each (asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define MMI_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "0"(hi), "r"(lo))
#define VU_QMTC2(v, n) __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(v))
#define VU_MULAX(a, b) __asm__ volatile("vmulax.xyzw ACC, $vf" #a ", $vf" #b "x")
#define VU_MADDAY(a, b) __asm__ volatile("vmadday.xyzw ACC, $vf" #a ", $vf" #b "y")
#define VU_MADDAZ(a, b) __asm__ volatile("vmaddaz.xyzw ACC, $vf" #a ", $vf" #b "z")
#define VU_MADDW(d, a, b) __asm__ volatile("vmaddw.xyzw $vf" #d ", $vf" #a ", $vf" #b "w")
#define VU_MOVE(d, s) __asm__ volatile("vmove.xyzw $vf" #d ", $vf" #s)
#define VU_MINI(d, a, b) __asm__ volatile("vmini.xyzw $vf" #d ", $vf" #a ", $vf" #b)
#define VU_MAX(d, a, b) __asm__ volatile("vmax.xyzw $vf" #d ", $vf" #a ", $vf" #b)

struct Vec3 { f32 x, y, z; };

/* Three floats read as one 64-bit and one 32-bit word (no 16-byte alignment). */
struct Point {
    u64 xy;
    u32 z;
} __attribute__((packed));

/* Names inferred from the message for an empty list. */
struct Bound {
    char pad0[1];
    u8 count;
    char pad2[2];
    Point *points;
};

struct ModelSet {
    char pad00[0x38];
    Bound *bound;
};

struct Model {
    char pad00[0x18];
    ModelSet *set;
};

struct CarModel {
    Model *model;
};

extern "C" void func_0057D9C0(const char *fmt, ...);

/* vf1 = the point p. */
static inline void load_point(Point *p) {
    u128 v;
    u64 xy = p->xy;
    u32 z = p->z;
    MMI_PCPYLD(v, z, xy);
    VU_QMTC2(v, 1);
}

/* vf1 = the VU0 matrix vf28-vf31 applied to vf1, with w = 1. */
static inline void transform() {
    VU_MULAX(28, 1);
    VU_MADDAY(29, 1);
    VU_MADDAZ(30, 1);
    VU_MADDW(1, 31, 0);
}

/* The axis-aligned box (min, max) of the model's bound points under the current matrix; zero when
   the model has no bound points. Nothing is written when there is no model. */
extern "C" void func_00451238(CarModel *self, Vec3 *min, Vec3 *max) {
    Model *model = self->model;

    if (model != 0) {
        Bound *bound = model->set->bound;
        int n = bound->count;
        if (n == 0) {
            func_0057D9C0("no bound..\n");
            min->x = min->y = min->z = 0.0f;
            max->x = max->y = max->z = 0.0f;
        } else {
            Point *p = bound->points;
            int i;
            VU_NOP();
            load_point(p);
            p++;
            transform();
            VU_MOVE(2, 1);
            VU_MOVE(3, 1);
            for (i = 1; i < n; i++) {
                load_point(p);
                p++;
                transform();
                VU_MINI(2, 2, 1);
                VU_MAX(3, 3, 1);
            }
            VU_GET_VEC3(2, min);
            VU_GET_VEC3(3, max);
        }
    }
}
