/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Vec() {}
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec(const Vec &v) { q = v.q; }
    Vec &operator=(const Vec &v) { q = v.q; return *this; }
    Vec &operator-=(const Vec &v) { f32 &tx = x, &ty = y, &tz = z; const f32 &vx = v.x, &vy = v.y, &vz = v.z; tx -= vx; ty -= vy; tz -= vz; return *this; }
    Vec &operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    f32 &operator[](int n) { return *(f32 *)((char *)this + n * 4); }
    const f32 &operator[](int n) const { return *(const f32 *)((const char *)this + n * 4); }
    f32 lengthSq() const { return x * x + y * y + z * z; }
} __attribute__((aligned(16)));
static inline Vec operator-(const Vec &a, const Vec &b) { Vec r(a); r -= b; return r; }

struct Quat {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Quat() {}
    Quat(const Quat &v) { q = v.q; }
    Quat &operator=(const Quat &v) { q = v.q; return *this; }
    Quat conj() const { Quat r; r.x = -x; r.y = -y; r.z = -z; r.w = w; return r; }
} __attribute__((aligned(16)));

struct Mat3 {
    u128 r[3];
    Mat3() {}
    Mat3(const Mat3 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; }
};
struct Joint { Vec pos; Quat rot; };

extern "C" {
void func_00421C58(Mat3 *out, const Quat *q);
void func_00489300(Vec *out, const Mat3 *m, const Vec *v);
void func_00486B38(Mat3 *dst, const Mat3 *src);
void func_00423BF8(Vec *out, const Vec *from, const Vec *to, f32 t, const Vec *hint);
}
extern Vec D_00622B40;

static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline f32 fabsf_(f32 a) { return __builtin_fabsf(a); }
static inline Vec scaled(const Vec &v, f32 f) { Vec r(v); r *= f; return r; }
static inline Vec normalized(const Vec &v) { Vec r(v); r *= rsqrt(r.lengthSq()); return r; }
static inline void setQ(Quat &r, f32 x, f32 y, f32 z, f32 w) { r.x = x; r.y = y; r.z = z; r.w = w; }
static inline Quat makeQuat(f32 x, f32 y, f32 z, f32 w) { Quat r; setQ(r, x, y, z, w); return r; }
static inline Vec operator*(const Mat3 &m, const Vec &v) { Vec r; func_00489300(&r, &m, &v); return r; }
static inline Mat3 transposed(const Mat3 &m) { Mat3 r; func_00486B38(&r, &m); return r; }
static inline f32 dot(const Vec &a, const Vec &b) { f32 bx = b.x, ax = a.x, by = b.y, ay = a.y, bz = b.z, az = a.z; return ax * bx + ay * by + az * bz; }

static inline f32 dotI(const Vec &a, const Vec &b) { f32 bx = b[0], ax = a.x, by = b[1], ay = a.y, bz = b[2], az = a.z; return ax * bx + ay * by + az * bz; }
static inline void normalizeSafe(Vec *v) { f32 l = v->lengthSq(); if (0.0f < l) *v = scaled(*v, rsqrt(l)); }
#define PI_2 0x1.921fb4p+0f

extern "C" s32 func_0041C6F8(Vec *out, Joint *j, const Vec *axis, const Vec *base, const Vec *target, f32 reach, f32 angle) {
    Mat3 m;
    {
        Quat inv = makeQuat(-j->rot.x, -j->rot.y, -j->rot.z, j->rot.w);
        func_00421C58(&m, &inv);
    }
    Vec n = normalized(m * (*target - *base));
    if (0.0f < n[2]) *out = Vec(0.0f, -n[2], n[1]);
    else *out = Vec(-n[2], 0.0f, n[1]);
    normalizeSafe(out);
    f32 t = reach * clampf(n[2] + 0.5f, 0.0f, 1.0f);
    if (0.0f < angle) {
        f32 a = angle * 0.75f / PI_2;
        t = clampf(maxf(t, a), 0.0f, 1.0f);
    }
    Vec r;
    func_00423BF8(&r, out, axis, t, 0);
    func_00423BF8(out, &r, &D_00622B40, dot(n, *axis), axis);
    if (0x1.fae146p-1f < fabsf_(dotI(*out, n))) *out = n;
    normalizeSafe(out);
    *out = transposed(m) * *out;
    return 1;
}
