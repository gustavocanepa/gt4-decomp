/* compiler: ee-gcc2.96-nsa-as2004 */
#include "vu_macros.h"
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
#define VU_MADDZ(d, a, b) __asm__ volatile("vmaddz.xyzw $vf" #d ", $vf" #a ", $vf" #b "z")

struct World;

struct Vec3 { f32 x, y, z; };

/* Three floats read as one 64-bit and one 32-bit word (no 16-byte alignment). */
struct Point {
    u64 xy;
    u32 z;
} __attribute__((packed));

/* a / sqrt(b) */
static inline f32 rsqrt_s(f32 a, f32 b) {
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* out = the VU0 rotation vf28-vf30 applied to in (func_003E21D8 does the same with vf20-vf22). */
static inline void rotate(Vec3 *out, Vec3 *in) {
    u128 v;
    u32 z;
    u64 xy;

    VU_NOP();
    z = ((Point *)in)->z;
    xy = ((Point *)in)->xy;
    MMI_PCPYLD(v, z, xy);
    VU_QMTC2(v, 1);
    VU_MULAX(28, 1);
    VU_MADDAY(29, 1);
    VU_MADDZ(1, 30, 1);
    VU_GET_VEC3(1, out);
}

/* Spot factor of a light (purpose inferred): cos(angle between the view-space point and the rotated axis) to the power
   round(power), at most 32. 1 when the power rounds to 0, -1 when the point is behind the axis. */
extern "C" f32 func_003B7DD8(World *world, Vec3 *view, Vec3 *axis, f32 power) {
    int n = (int)(power + 0.5f);
    int i;
    Vec3 dir;
    f32 r, c;

    if (n == 0)
        return 1.0f;
    if (n > 32)
        n = 32;
    rotate(&dir, axis);
    r = rsqrt_s(dir.x * view->x + dir.y * view->y + dir.z * view->z,
                view->x * view->x + view->y * view->y + view->z * view->z);
    if (r < 0.0f)
        return -1.0f;
    c = r;
    for (i = 0; i < n - 1; i++)
        r *= c;
    return r;
}
