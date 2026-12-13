/* compiler: ee-gcc2.96-stl */
/* Aims a body's three-joint chain at a target: func_00420AA8 solves the chain against the grip, then the body and each
 * joint (spine[0..2]) are turned about their func_0041B9E0 axes by angles spread along the chain by joint length.
 * Joint rotations are read and written through Joint::rotation(), which returns a reference; in gcc 2.96 that marks
 * the result unchanging, so its spill slot does not depend on the quaternion stores and the calls are scheduled as in
 * the original. */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Vec() {}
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
    Quat &operator*=(f32 s) { x *= s; y *= s; z *= s; w *= s; return *this; }
    f32 lengthSq() const { return x * x + y * y + z * z + w * w; }
} __attribute__((aligned(16)));

struct Angle {
    f32 a;
    Angle() {}
    Angle(f32 v) : a(v) {}
    Angle(const Angle &o) : a(o.a) {}
    f32 value() const { return a; }
    Angle operator-() const { return Angle(-a); }
};

struct Mat3 { u128 r[3]; };

struct Joint {
    Vec pos;
    Quat rot;
    void *vt;
    Quat &rotation() { return rot; }
    char pad24[0x50 - 0x24];
};
struct Body : Joint {
    char pad50[0x250 - 0x50];
    Joint spine[3];     /* 0x250 */
};
struct Grip {
    Quat wheel;         /* 0x00 */
    Vec posL;           /* 0x10 */
    char pad20[0x40 - 0x20];
    Vec shoulder;       /* 0x40 */
    char pad50[0xB0 - 0x50];
    Vec up;             /* 0xB0 */
};
struct Params {
    char pad00[0x50];
    f32 bendTop;        /* 0x50 */
    f32 lean;           /* 0x54 */
    f32 bendBase;       /* 0x58 */
    char pad5C[0x74 - 0x5C];
    f32 twist;          /* 0x74 */
    char pad78[0xC8 - 0x78];
    s32 fixedSpine;     /* 0xC8 */
};
struct Debug {
    char pad00[0xC0];
    Vec forward;        /* 0xC0 */
    char padD0[0xF0 - 0xD0];
    Vec up;             /* 0xF0 */
};

struct Result { char pad[0x20]; };

extern "C" {
Vec func_00421DC0(const Quat *q);
void func_004878C0(Quat *q, const Vec *axis, f32 angle);
f32 func_0041B9D8(Joint *j);
Vec func_0041B898(Joint *j);
Vec func_0041B9E0(Joint *j);
s32 func_00420AA8(s32 *flag, Joint *j1, Joint *j2, Joint *j3, f32 l1, f32 l2, f32 l3, const Vec *pole, const Vec *base, const Vec *target,
                  const Vec *axis, const Vec *up, const Angle &minAngle, s32 mode);
Vec Numerical_Math__Quaternion__rotate(const Quat *q, const Vec *v);
Angle func_00423AA0(const Vec *a, const Vec *b, const Vec *axis);
Debug *func_00418FF8(Debug *d, const Grip *g);
Mat3 *func_00421C58(Mat3 *out, const Quat *q);
void func_00489300(Vec *out, const Mat3 *m, const Vec *v);
}
extern Vec D_00622B10;
extern Vec D_00622B20;
extern Vec D_00622B50;

static inline void setQ(Quat &r, f32 x, f32 y, f32 z, f32 w) { r.x = x; r.y = y; r.z = z; r.w = w; }
static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline Vec scaled(const Vec &v, f32 f) { Vec r(v); r *= f; return r; }
static inline Quat normalized(const Quat &v) { Quat r(v); r *= rsqrt(r.lengthSq()); return r; }
static inline void turn(Quat *q, const Vec &axis, const Angle &a) { func_004878C0(q, &axis, a.a); }
static inline Vec operator*(const Mat3 &m, const Vec &v) { Vec r; func_00489300(&r, &m, &v); return r; }
struct LinearMap {
    f32 scale, offset;
    LinearMap(f32 s, f32 o) : scale(s), offset(o) {}
    f32 operator()(f32 v) const { return scale * v + offset; }
};
static inline f32 mulf(f32 a, f32 b) { return a * b; }
static inline f32 clampMap(const LinearMap &m, const f32 &v, f32 lo, f32 hi) { return clampf(m(v), lo, hi); }

extern "C" s32 func_0041CB20(Params *p, Body *b, Grip *g, const Vec *target, Result *res, Debug *dbg) {
    Result local;
    s32 mode = 1;
    b->pos = g->posL;
    {
        Quat q = g->wheel;
        Vec x = func_00421DC0(&q);
        turn(&q, x, -Angle(p->lean));
        b->rotation() = q;
    }
    Quat w;
    setQ(w, g->posL.x, g->posL.y, g->posL.z, 1.0f);
    {
        Angle minAngle(0x1.0c1520p+1f);
        s32 flag;
        func_00420AA8(&flag, &b->spine[0], &b->spine[1], &b->spine[2], func_0041B9D8(&b->spine[0]), func_0041B9D8(&b->spine[1]),
                      func_0041B9D8(&b->spine[2]), &g->up, &func_0041B898(b), &g->shoulder, &D_00622B10, &D_00622B50, minAngle, mode);
    }
    if (!p->fixedSpine) {
        f32 l0 = func_0041B9D8(b);
        f32 l1 = func_0041B9D8(&b->spine[0]);
        f32 lo = p->bendBase;
        f32 hi = Angle(p->bendTop).value();
        f32 k = (hi - lo) / (l0 + l1);
        Quat q;
        q = b->rotation();
        turn(&q, func_0041B9E0(b), Angle(lo));
        b->rotation() = q;
        q = b->spine[0].rotation();
        turn(&q, func_0041B9E0(&b->spine[0]), Angle(lo + k * l0));
        b->spine[0].rotation() = q;
        q = b->spine[1].rotation();
        turn(&q, func_0041B9E0(&b->spine[1]), Angle(hi - k * l1));
        b->spine[1].rotation() = q;
        q = b->spine[2].rotation();
        turn(&q, func_0041B9E0(&b->spine[2]), Angle(hi));
        b->spine[2].rotation() = q;
        if (target) {
            Vec v = *target - b->spine[2].pos;
            v[1] = 0.0f;
            f32 l = v.lengthSq();
            if (0x1.a36e2ep-14f < l) {
                q = b->spine[2].rotation();
                Vec fwd = Numerical_Math__Quaternion__rotate(&q, &D_00622B20);
                v = scaled(v, rsqrt(l));
                Vec axis = func_0041B9E0(&b->spine[2]);
                f32 tw = func_00423AA0(&fwd, &v, &axis).value() * 0.25f;
                if (axis[1] < 0x1.999998p-3f) {
                    tw *= clampMap(LinearMap(5.0f, mulf(-5.0f, 0.0f)), axis[1], 0.0f, 1.0f);
                }
                tw = clampf(tw, -0x1.657182p-2f, 0x1.657182p-2f) * p->twist;
                turn(&q, func_0041B9E0(&b->spine[2]), Angle(tw));
                b->spine[2].rotation() = q;
                q = b->spine[1].rotation();
                turn(&q, func_0041B9E0(&b->spine[1]), Angle(tw * 0.5f));
                b->spine[1].rotation() = q;
            }
        }
    }
    b->spine[2].rotation() = normalized(b->spine[2].rotation());
    if (dbg) {
        func_00418FF8(dbg, g);
        Mat3 m;
        Quat wq = g->wheel;
        func_00421C58(&m, &wq);
        Vec f = m * D_00622B20;
        dbg->forward = f;
        dbg->up = g->up;
    }
    return 1;
}
