/* compiler: ee-gcc2.96-nsa-nogcse */
/* NOT MATCHING: 13 of 458 instructions differ. Not part of the build. */
/* D359 (prototype sweep): func_003FE7B0 declared in its matched definition's order (s32, V3 *, V3 *, V3 *, s32 *, f32 margin), the 0.15f margin passed last; equal count. */
/* D92 policy audit: without the single-use pointer aliases pr, ph, pv, po, pt and py (the shared pb walker is kept) (rejected constructs) the draft is 383 of 458 (the rules count that figure). */
/* D203 ruling: in the clean form the info test is written if (info < 0) { a.y = F(0x1B8); } else
 * { if (a.y < gy) a.y = gy; } (an equivalent branch order): 377 of 458 (work/r299/clean_003814A0_377.cpp). */
/* Residue: register allocation and scheduling differences only; see knowledge/attempts.jsonl for 003814a0. */
#include "types.h"

static inline float sqrt_s(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

struct V3 { f32 x, y, z; };
static inline void setv(V3 *p, f32 x, f32 y, f32 z) { p->x = x; p->y = y; p->z = z; }

struct Rot {
    s32 type;
    f32 ang;
    V3 v;
    char pad[0xC];
};

#define F(o) (*(f32 *)((char *)self + (o)))
#define I(o) (*(s32 *)((char *)self + (o)))
#define U64(o) (*(u64 *)((char *)self + (o)))
#define P(o) ((void *)((char *)self + (o)))

struct Holder { char pad[0x10]; char *car; };

extern "C" void func_0036F710(void *, f32, f32, f32, f32);
extern "C" s32 func_0036EC60(s32);
extern "C" void func_00384928(void *, s32, f32, f32);
extern "C" f32 func_0036F7D8(void *, f32);
extern "C" f32 func_0036F778(void *, f32);
extern "C" void func_005F5040(void *, void *);
extern "C" V3 *func_005F5268(void *, void *);
extern "C" V3 *func_005F5230(void *, void *);
extern "C" f32 func_005F5010(void *);
extern "C" f32 func_0036EAD8(f32);
extern "C" f32 func_00381428(f32);
extern "C" void func_003FCE70(void *);
extern "C" void func_003FCEA8(void *, V3 *, void *, f32);
extern "C" f32 func_00344798(void *, f32);
extern "C" f32 func_003447F8(void *, f32);
extern "C" f32 func_00344828(void *, f32);
extern "C" s32 func_003FE7B0(s32, V3 *, V3 *, V3 *, s32 *, f32);
extern "C" f32 func_003FE358(s32, V3 *, s32 *);
extern "C" f32 func_0036EA98(V3 *);
extern "C" f32 func_0036EA50(V3 *);
extern "C" void func_004A0690(void);
extern "C" void func_004A53F8(void);
extern "C" void func_004A7454(void);
extern "C" f32 func_00384A20(void *);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A79D8(f32);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7550(void *);
extern "C" void func_004A5400(void);
extern "C" s32 func_004A06F0(void);

static inline void cpv(void *from, V3 *dst) { func_005F5040(from, dst); }
static inline void subv(V3 *dst, void *v) { func_005F5268(dst, v); }
static inline void addv(V3 *dst, void *v) { func_005F5230(dst, v); }
static inline void sclv(V3 *v, f32 t) { v->y *= t; v->x *= t; v->z *= t; }
static inline void scl(f32 &x, f32 &y, f32 &z, f32 t) { x *= t; y *= t; z *= t; }

extern "C" s32 func_003814A0(char *self, void *a1, void *a2, Holder *h) {
    char *hc = h->car;
    if (hc == 0) return 1;
    {
        V3 a;
        V3 b;
        V3 *pb = &b;
        char *car = *(char **)(hc + 0x18);
        f32 one = 1.0f;
        f32 zero = 0.0f;
        s32 slow = 1;
        if (!(F(0x1E8) < 0.3f)) slow = 0;
        char ease[0x20];
        V3 hit;
        V3 tmp;
        V3 out;
        Rot rot;
        s32 info;
        f32 k = 0.1f;
        F(0x22C) = zero;
        F(0x230) = zero;
        void *p20C = P(0x20C);
        func_0036F710(ease, k, F(0x1D4), one, 0.01f);
        I(0x184) = func_0036EC60(I(0x184));
        f32 fov = F(0x200);
        s32 seed = I(0x180);
        func_00384928(p20C, seed, one, k);
        void *p21C = P(0x21C);
        func_00384928(p21C, seed, one, k);
        f32 t = (f32)I(0x184) / F(0x188);
        if (t <= zero) t = zero;
        if (one <= t) t = one;
        t = one - t;
        if (slow) t = func_0036F7D8(P(0x1D8), t);
        if (I(0x198) == 2) t = F(0x19C);
        f32 u = one - func_0036F778(ease, one - t);
        if (slow) t = u;
        one = F(0x208) + (F(0x204) - F(0x208)) * u;
        cpv(P(0x1BC), pb);
        subv(pb, P(0x1C8));
        sclv(pb, u);
        addv(pb, P(0x1C8));
        cpv(P(0x1A0), &a);
        subv(&a, P(0x1AC));
        scl(a.x, a.y, a.z, u);
        addv(&a, P(0x1AC));
        f32 ang = F(0x1EC) + t * F(0x1F0) * F(0x1F4);
        ang = func_0036EAD8(ang + F(0x1FC));
        switch ((s32)ang / 90) {
        case 0:
            ang = func_00381428(ang);
            break;
        case 4:
            ang = func_00381428(ang - 360.0f);
            break;
        case 1:
            ang = 180.0f - func_00381428(180.0f - ang);
            break;
        case 2:
            ang = func_00381428(ang - 180.0f) + 180.0f;
            break;
        case 3:
            ang = 360.0f - func_00381428(360.0f - ang);
            break;
        }
        f32 z2 = 0.0f;
        ang = func_0036EAD8(ang - F(0x1FC));
        Rot *pr = &rot;
        V3 *ph = &hit;
        V3 *pv = &rot.v;
        V3 *po = &out;
        func_003FCE70(pr);
        rot.ang = ang;
        rot.type = 2;
        V3 *pt = &tmp;
        f32 *py = &a.y;
        setv(pv, z2, *py, a.z);
        func_005F5040(pb, pt);
        func_003FCEA8(pr, pt, car, z2);
        setv(ph, func_00344798(car, z2), func_003447F8(car, z2), func_00344828(car, z2));
        s32 *pi = &info;
        s32 grp = I(0x190);
        info = *(s32 *)(car + 0x5AC);
        s32 hitw = func_003FE7B0(grp, ph, pt, po, pi, 0.15f);
        if (hitw != 0) F(0x22C) = 1.4f;
        info = -1;
        f32 gy = func_003FE358(I(0x190), po, pi) + 0.2f;
        func_005F5040(po, &a);
        if (info >= 0) {
            if (*py < gy) *py = gy;
        } else {
            *py = F(0x1B8);
        }
        func_003FCE70(pr);
        rot.type = 2;
        func_005F5040(pb, pt);
        func_003FCEA8(pr, pt, car, 0.0f);
        func_005F5040(pt, pb);
        u64 hv = (u64)(hitw & 0xFF) << 32;
        u64 m = U64(0x188) & 0xFFFFFF00FFFFFFFFULL;
        F(0x1B8) = a.y;
        I(0x194) = info;
        U64(0x188) = m | hv;
        func_005F5040(pb, ph);
        func_005F5268(ph, &a);
        f32 len = sqrt_s(func_005F5010(ph));
        f32 yaw = func_0036EA98(ph);
        f32 pitch = func_0036EA50(ph);
        if (pitch <= -40.0f) pitch = -40.0f;
        if (40.0f <= pitch) pitch = 40.0f;
        U64(0x188) = U64(0x188) & 0xFFFF00FFFFFFFFFFULL;
        F(0x8) = len;
        F(0xC) = fov;
        func_004A0690();
        func_004A53F8();
        func_004A7454();
        s32 mode = I(0x198);
        if (mode < 3) if (mode > 0) {
            f32 d = 20.0f;
            func_004A7988(func_00384A20(p20C) * fov / d);
            func_004A79B0(func_00384A20(p21C) * fov / d);
        }
        f32 z3 = 0.0f;
        func_004A79D8(one);
        func_004A7988(pitch);
        func_004A79B0(yaw);
        float &ay3 = a.y;
        float &az3 = a.z;
        func_004A7844(-a.x, -ay3, -az3);
        func_004A7550(P(0x100));
        func_004A5400();
        func_004A06F0();
        F(0x50) = pitch;
        f32 &ux = F(0x40);
        f32 &uy = F(0x44);
        f32 &uz = F(0x48);
        F(0x54) = one;
        ux = z3;
        uy = -ay3;
        uz = -az3;
        F(0x4C) = yaw;
        ux = -b.x;
        uy = -b.y;
        uz = -b.z;
        F(0x38) = z3;
        F(0x3C) = z3;
        F(0x28) = -func_00344798(car, z3);
        F(0x2C) = -func_003447F8(car, z3);
        F(0x30) = -func_00344828(car, z3);
        I(0xEC) = 0x4000;
    }
    return 1;
}
