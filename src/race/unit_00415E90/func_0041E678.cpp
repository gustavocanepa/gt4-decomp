/* compiler: ee-gcc2.96-no-strict-aliasing */
/* func_0041E678 (inferred): poses the driver's legs. Places both hips in world space, derives a knee
 * pole for each leg from the direction to its grip target and Params::lift, solves each two-bone leg
 * with func_00420510, bends the knees by Params::bend, puts the feet at the ends of the shins and
 * applies the twist and roll of each foot. Writes the reached flags to `res` and the poles to `dbg`
 * if given. Returns 1. Rotations come in pairs: [0] is the left leg, [1] the right.
 * Type, field and helper names are inferred. */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Vec() {}
    f32 &X() { return x; }
    f32 &Y() { return y; }
    f32 &Z() { return z; }
    f32 &W() { return w; }
    const f32 &X() const { return x; }
    const f32 &Y() const { return y; }
    const f32 &Z() const { return z; }
    Vec(f32 a, f32 b, f32 c) { X() = a; Y() = b; Z() = c; }
    Vec(const f32 &a, const f32 &b, const f32 &c, const f32 &d) { X() = a; Y() = b; Z() = c; W() = d; }
    Vec(const Vec &v) { q = v.q; }
    Vec &operator=(const Vec &v) { q = v.q; return *this; }
    Vec &operator-=(const Vec &v) { X() -= v.X(); Y() -= v.Y(); Z() -= v.Z(); return *this; }
    Vec &operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    void set(const f32 &a, const f32 &b, const f32 &c) { x = a; y = b; z = c; }
    void setNeg(const Vec &v) { X() = -v.x; Y() = -v.y; Z() = -v.z; }
    Vec operator-() const { Vec r; r.setNeg(*this); return r; }
    Vec xyz() const { return Vec(X(), Y(), Z()); }
    Vec point() const { return Vec(x, y, z, 1.0f); }
    f32 lengthSq() const { return x * x + y * y + z * z; }
} __attribute__((aligned(16)));
static inline Vec operator-(const Vec &a, const Vec &b) { Vec r(a); r -= b; return r; }

struct Quat {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Quat() {}
    Quat(const Quat &v) { q = v.q; }
    Quat &operator=(const Quat &v) { q = v.q; return *this; }
} __attribute__((aligned(16)));

struct Degree {
    f32 d;
    Degree(f32 v) : d(v) {}
    Degree(const Degree &o) : d(o.d) {}
};
struct Angle {
    f32 a;
    Angle() {}
    Angle(f32 v) : a(v) {}
    Angle(const Angle &o) : a(o.a) {}
    Angle &set(const Degree &d) __asm__("func_00420FC8");
    f32 value() const { return a; }
    Angle operator-() const { return Angle(-a); }
};

struct Mat3;
extern "C" void func_00421C58(Mat3 *out, const Quat *q);
struct Mat3 {
    union { u128 r[3]; f32 f[3][4]; };
    Mat3() {}
    Mat3(const Quat &q) { func_00421C58(this, &q); }
    Mat3(const Mat3 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; }
    Mat3 &operator=(const Mat3 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; return *this; }
};
struct Matrix { u128 r[4]; };
struct Xform { Vec pos; Mat3 m; };

struct Joint {
    Vec pos;
    Quat rot;
    char pad20[0x50 - 0x20];
};

struct Body {
    Vec pos;            /* 0x00 */
    Quat rot;           /* 0x10 */
    char pad20[0x50 - 0x20];
    Vec hipOfsL;        /* 0x50 */
    Vec hipOfsR;        /* 0x60 */
    Joint upperL;       /* 0x70 */
    Joint upperR;       /* 0xC0 */
    Joint lowerL;       /* 0x110 */
    Joint lowerR;       /* 0x160 */
    Joint footL;        /* 0x1B0 */
    Joint footR;        /* 0x200 */
};

struct Grip {
    char pad0[0x20];
    Vec targetL_;       /* 0x20 */
    Vec targetR_;       /* 0x30 */
    const Vec &targetL() const { return targetL_; }
    const Vec &targetR() const { return targetR_; }
};

struct Params {
    char pad0[0x8];
    f32 liftL;          /* 0x08 */
    f32 liftR;          /* 0x0C */
    f32 bendL;          /* 0x10 */
    f32 bendR;          /* 0x14 */
    char pad18[0x30 - 0x18];
    f32 twistL;         /* 0x30 */
    f32 twistR;         /* 0x34 */
    f32 rollL;          /* 0x38 */
    f32 rollR;          /* 0x3C */
};

struct Result {
    s32 pad0;
    s32 reachedL;
    s32 reachedR;
    char pad[0x20 - 0xC];
    void setReachedL(const s32 &v) { reachedL = v; }
    void setReachedR(const s32 &v) { reachedR = v; }
};
struct Debug {
    char pad[0xD0];
    Vec poleL;
    Vec poleR;
};

extern "C" {
Matrix func_00418880(const Body *b);
void func_004894E8(f32 *out, const Matrix *m, const Vec *v);
Mat3 func_00486B38(const Mat3 *src);
Vec func_004187A0(Xform *xf, const Vec *v);
void func_00489300(Vec *out, const Mat3 *m, const Vec *v);
void func_00487A58(Quat *q, f32 angle);
void func_00488948(Quat *q, const Vec *from, const Vec *to);
Vec func_00421DC0(const Quat *q);
Vec func_00421D50(const Quat *q);
f32 func_0041B9D8(Joint *j);
Vec func_0041B898(Joint *j);
Vec func_0041B9E0(Joint *j);
s32 func_00420510(s32 *flag, Joint *upper, Joint *lower, f32 l1, f32 l2, const Vec *pole, const Vec *base, const Vec *target, const Vec *axis, const Vec *up, f32 tol,
                  const Angle &minAngle, s32 mode);
f32 func_0059D2A0(f32);
void func_00487830(Quat *out, const Vec *axis, f32 angle);
void func_004878C0(Quat *q, const Vec *axis, f32 angle);
void func_0048D510(Quat *q, const Quat *r);
}
extern Vec D_00622B20;
extern Vec D_00622B40;

#define PI 0x1.921fb4p+1f
#define PI_2_ 0x1.921fb4p+0f
#define LIM 0x1.41b2f4p+0f

static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline Vec normalized(const Vec &v) { Vec r(v); r *= rsqrt(r.lengthSq()); return r; }
static inline Vec operator*(const Matrix &m, const Vec &v) { Vec r; func_004894E8(&r.x, &m, &v); return r; }
static inline Vec operator*(const Mat3 &m, const Vec &v) { Vec r; func_00489300(&r, &m, &v); return r; }
static inline Mat3 transposed(const Mat3 &m) { Mat3 r = func_00486B38(&m); return r; }
static inline f32 dot(const Vec &a, const Vec &b) { f32 bx = b.x, ax = a.x, by = b.y, ay = a.y, bz = b.z, az = a.z; return ax * bx + ay * by + az * bz; }
static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline f32 angleBetween(const Vec &a, const Vec &b) { f32 c = dot(a, b); return PI_2_ - func_0059D2A0(clampf(c, -1.0f, 1.0f)); }
static inline void rotX(Quat *q, const Angle &a) { func_00487A58(q, a.a); }
static inline void setRot(Quat *q, const Vec &axis, const Angle &a) { func_00487830(q, &axis, a.a); }
static inline void turn(Quat *q, const Vec &axis, const Angle &a) { func_004878C0(q, &axis, a.a); }
static inline Quat &operator*=(Quat &a, const Quat &b) { func_0048D510(&a, &b); return a; }

static inline void legPoles(Params *p, Body *b, Grip *g, Vec &right, Vec &left, Vec &poleL, Vec &poleR)
{
    Mat3 m(b->rot);
    Mat3 mt = transposed(m);
    Xform xf;
    xf.pos = b->pos;
    func_00421C58(&xf.m, &b->rot);
    right.set(m.f[0][0], m.f[0][1], m.f[0][2]);
    left = -right;
    Vec dL = g->targetL() - func_004187A0(&xf, &b->hipOfsL);
    Vec dR = g->targetR() - func_004187A0(&xf, &b->hipOfsR);
    dL = normalized(mt * dL);
    dR = normalized(mt * dR);
    Quat q[2];
    rotX(&q[0], Angle(p->liftL * 0.5f * PI));
    rotX(&q[1], Angle(p->liftR * -0.5f * PI));
    func_00488948(&q[0], &D_00622B40, &dL);
    func_00488948(&q[1], &D_00622B40, &dR);
    poleL = func_00421DC0(&q[0]);
    poleR = func_00421DC0(&q[1]);
    poleL = m * poleL;
    poleR = m * poleR;
}

extern "C" s32 func_0041E678(Params *p, Body *b, Grip *g, const Vec *unused, Result *res, Debug *dbg) {
    Vec hipL = b->hipOfsL.point();
    Vec hipR = b->hipOfsR.point();
    Result local;
    s32 flag;
    if (res == 0) res = &local;
    hipL = func_00418880(b) * hipL;
    hipR = func_00418880(b) * hipR;
    Vec right, left;
    Vec poleL, poleR;
    legPoles(p, b, g, right, left, poleL, poleR);
    if (dbg) {
        dbg->poleL = poleL;
        dbg->poleR = poleR;
    }
    {
        Angle minAngle;
        Degree five(5.0f);
        minAngle.set(five);
        func_00420510(&flag, &b->upperL, &b->lowerL, func_0041B9D8(&b->upperL), func_0041B9D8(&b->lowerL), &poleL,
                      &hipL.xyz(), &g->targetL(), &D_00622B40, &D_00622B20, 0.0f, minAngle, 0);
        res->setReachedL(flag);
    }
    {
        Angle minAngle;
        Degree five(5.0f);
        minAngle.set(five);
        func_00420510(&flag, &b->upperR, &b->lowerR, func_0041B9D8(&b->upperR), func_0041B9D8(&b->lowerR), &poleR,
                      &hipR.xyz(), &g->targetR(), &D_00622B40, &D_00622B20, 0.0f, minAngle, 0);
        res->setReachedR(flag);
    }
    Vec kneeL = func_00421DC0(&b->lowerL.rot);
    Vec kneeR = func_00421DC0(&b->lowerR.rot);
    f32 angL = PI_2_ - angleBetween(kneeL, right);
    f32 angR = PI_2_ - angleBetween(kneeR, left);
    if (LIM < angL) angL = LIM;
    else if (angL < 0.0f) angL = 0.0f;
    if (LIM < angR) angR = LIM;
    else if (angR < 0.0f) angR = 0.0f;
    angL *= p->bendL * 0.5f;
    angR *= p->bendR * 0.5f;
    Quat q[2];
    q[0] = b->lowerL.rot;
    q[1] = b->lowerR.rot;
    Quat bend[2];
    setRot(&bend[0], func_0041B9E0(&b->lowerL), Angle(angL));
    setRot(&bend[1], func_0041B9E0(&b->lowerR), Angle(-angR));
    q[0] *= bend[0];
    q[1] *= bend[1];
    b->lowerL.rot = q[0];
    b->lowerR.rot = q[1];
    b->footL.pos = func_0041B898(&b->lowerL);
    b->footR.pos = func_0041B898(&b->lowerR);
    q[0] *= bend[0];
    q[1] *= bend[1];
    b->footL.rot = q[0];
    b->footR.rot = q[1];
    f32 twL = (p->twistL - 0.5f) * LIM;
    f32 twR = (p->twistR - 0.5f) * -LIM;
    turn(&q[0], func_0041B9E0(&b->footL), Angle(twL));
    turn(&q[1], func_0041B9E0(&b->footR), Angle(twR));
    f32 rollL = p->rollL;
    f32 rollR = -Angle(p->rollR).value();
    Vec axisL = func_00421D50(&q[0]);
    Vec axisR = -func_00421D50(&q[1]);
    turn(&q[0], axisL, rollL);
    turn(&q[1], axisR, rollR);
    b->footL.rot = q[0];
    b->footR.rot = q[1];
    return 1;
}
