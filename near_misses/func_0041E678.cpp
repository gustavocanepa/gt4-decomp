/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 59 of 601 instructions differ (41 aligned diff-lines). Not part of the build. */
/* Leg IK pass (inferred): places both hips in world space, derives a knee pole per leg from the
 * grip targets, solves each two-bone chain with func_00420510, bends the knees by Params::bend,
 * copies the shin end into the feet and twists/rolls each foot.
 * What is left (see attempts.jsonl): global-alloc ties 1.0 (11 refs over 722 insns, 457) with
 * 0.0 (5 over 222, 450) and so gives 1.0 $f22 and 0.0 $f24 (retail: the other way round); sched2
 * hoists the PI load to the entry (retail: after the second func_00418880); the hip field loads
 * and the target-pointer reloads before both func_00420510 calls are one slot apart. */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Vec() {}
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec(const f32 &a, const f32 &b, const f32 &c, const f32 &d) { x = a; y = b; z = c; w = d; }
    Vec(const Vec &v) { q = v.q; }
    Vec &operator=(const Vec &v) { q = v.q; return *this; }
    Vec &operator-=(const Vec &v) { f32 &tx = x, &ty = y, &tz = z; const f32 &vx = v.x, &vy = v.y, &vz = v.z; tx -= vx; ty -= vy; tz -= vz; return *this; }
    Vec &operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    void set(const f32 &a, const f32 &b, const f32 &c) { x = a; y = b; z = c; }
    void setNeg(const Vec &v) { f32 &tx = x, &ty = y, &tz = z; tx = -v.x; ty = -v.y; tz = -v.z; }
    Vec operator-() const { Vec r; r.setNeg(*this); return r; }
    Vec xyz() const { return Vec(x, y, z); }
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
    Vec targetL;        /* 0x20 */
    Vec targetR;        /* 0x30 */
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
    void setPoles(const Vec *l, const Vec *r) { if (l) poleL = *l; if (r) poleR = *r; }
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
template <class T> static inline T clampT(const T &v, const T &lo, const T &hi) { return minf(maxf(v, lo), hi); }
static inline f32 angleBetween(const Vec &a, const Vec &b) { f32 c = dot(a, b); return PI_2_ - func_0059D2A0(clampT(c, -1.0f, 1.0f)); }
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
    Vec dL = g->targetL - func_004187A0(&xf, &b->hipOfsL);
    Vec dR = g->targetR - func_004187A0(&xf, &b->hipOfsR);
    dL = normalized(mt * dL);
    dR = normalized(mt * dR);
    Quat qL, qR;
    rotX(&qL, Angle(p->liftL * 0.5f * PI));
    rotX(&qR, Angle(p->liftR * -0.5f * PI));
    func_00488948(&qL, &D_00622B40, &dL);
    func_00488948(&qR, &D_00622B40, &dR);
    poleL = func_00421DC0(&qL);
    poleR = func_00421DC0(&qR);
    poleL = m * poleL;
    poleR = m * poleR;
}

extern "C" s32 func_0041E678(Params *p, Body *b, Grip *g, s32 unused, Result *res, Debug *dbg) {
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
    if (dbg)
        dbg->setPoles(&poleL, &poleR);
    {
        Angle minAngle;
        Degree five(5.0f);
        minAngle.set(five);
        func_00420510(&flag, &b->upperL, &b->lowerL, func_0041B9D8(&b->upperL), func_0041B9D8(&b->lowerL), &poleL,
                      &hipL.xyz(), &g->targetL, &D_00622B40, &D_00622B20, 0.0f, minAngle, 0);
        res->setReachedL(flag);
    }
    {
        Angle minAngle;
        Degree five(5.0f);
        minAngle.set(five);
        func_00420510(&flag, &b->upperR, &b->lowerR, func_0041B9D8(&b->upperR), func_0041B9D8(&b->lowerR), &poleR,
                      &hipR.xyz(), &g->targetR, &D_00622B40, &D_00622B20, 0.0f, minAngle, 0);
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
    Quat qL = b->lowerL.rot;
    Quat qR = b->lowerR.rot;
    Quat rL, rR;
    setRot(&rL, func_0041B9E0(&b->lowerL), Angle(angL));
    setRot(&rR, func_0041B9E0(&b->lowerR), Angle(-angR));
    qL *= rL;
    qR *= rR;
    b->lowerL.rot = qL;
    b->lowerR.rot = qR;
    b->footL.pos = func_0041B898(&b->lowerL);
    b->footR.pos = func_0041B898(&b->lowerR);
    qL *= rL;
    qR *= rR;
    b->footL.rot = qL;
    b->footR.rot = qR;
    f32 twL = (p->twistL - 0.5f) * LIM;
    f32 twR = (p->twistR - 0.5f) * -LIM;
    turn(&qL, func_0041B9E0(&b->footL), Angle(twL));
    turn(&qR, func_0041B9E0(&b->footR), Angle(twR));
    f32 rollL = p->rollL;
    f32 rollR = -Angle(p->rollR).value();
    Vec axisL = func_00421D50(&qL);
    Vec axisR = -func_00421D50(&qR);
    turn(&qL, axisL, rollL);
    turn(&qR, axisR, rollR);
    b->footL.rot = qL;
    b->footR.rot = qR;
    return 1;
}
