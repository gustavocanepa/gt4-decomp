/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Vec() {}
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec xyz() const { return Vec(x, y, z); }
    Vec(const f32 &a, const f32 &b, const f32 &c, const f32 &d) { x = a; y = b; z = c; w = d; }
    Vec(const Vec &v) { q = v.q; }
    void set(const f32 &a, const f32 &b, const f32 &c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &v) { q = v.q; return *this; }
    Vec &operator-=(const Vec &v) { f32 &tx = x, &ty = y, &tz = z; const f32 &vx = v.x, &vy = v.y, &vz = v.z; tx -= vx; ty -= vy; tz -= vz; return *this; }
    Vec &operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    void setNeg(const Vec &v) { f32 &tx = x, &ty = y, &tz = z; tx = -v.x; ty = -v.y; tz = -v.z; }
    Vec operator-() const { Vec r; r.setNeg(*this); return r; }
    Vec point() const { return Vec(x, y, z, 1.0f); }
    f32 lengthSq() const { return x * x + y * y + z * z; }
} __attribute__((aligned(16)));
static inline Vec operator-(const Vec &a, const Vec &b) { Vec r(a); r -= b; return r; }

struct Quat {
    union { u128 q; struct { f32 x, y, z, w; }; };
    Quat() {}
    Quat(const Quat &v) { q = v.q; }
    Quat(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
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
    Angle &operator-=(const Angle &o) { a -= o.a; return *this; }
};

struct Mat3;
extern "C" void func_00421C58(Mat3 *out, const Quat *q);
struct Mat3 {

    union { u128 r[3]; f32 f[3][4]; };
    Mat3() {}
    Mat3(const Quat &q) { func_00421C58(this, &q); }
    Mat3(const Mat3 &o) { r[0] = o.r[0]; r[1] = o.r[1]; r[2] = o.r[2]; }
};
struct Xform { Vec pos; Mat3 m; };

struct Joint {
    Vec pos;
    Quat rot;
    char pad20[0x50 - 0x20];
};


struct Result { s32 pad0; s32 reachedL; s32 reachedR; char pad[0x20 - 0xC]; };
struct Track { f32 cur; f32 f7C; f32 value() const { return cur; } };
extern "C" Quat func_0048D530(const Quat *a, const Quat *b);
struct Body {

    char pad0[0x2F0];
    Joint neck;         /* 0x2F0 */
    char pad340[0x4A0 - 0x340];
    Joint eye;          /* 0x4A0 */
    char pad4F0[0x630 - 0x4F0];
    Joint head;         /* 0x630 */
    Quat setEyeRot(const Quat &a, const Quat &c) { Quat r = func_0048D530(&a, &c); eye.rot = r; return r; }
};
struct Self {
    char pad0[0x60];
    f32 blend;          /* 0x60 */
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    Track track;        /* 0x78 */
    char pad80[0x90 - 0x80];
    Vec v90;            /* 0x90 */
    char padA0[0xD4 - 0xA0];
    s32 fD4;
};
extern "C" {
void func_00421C58(Mat3 *out, const Quat *q);
void func_00489300(Vec *out, const Mat3 *m, const Vec *v);
Vec func_00421DC0(const Quat *q);
Vec func_00421D50(const Quat *q);
Vec func_0041B898(Joint *j);
Vec func_0041B9E0(Joint *j);
void func_004878C0(Quat *q, const Vec *axis, f32 angle);
Vec Numerical_Math__Quaternion__rotate(const Quat *q, const Vec *v);
s32 func_0041FC00(Track *t, const Vec *in, Vec *out, f32 p);
void func_0041FEA0(Track *t, const Vec *a, const Vec *b, f32 p, f32 q);
void func_0041FA68(Track *t, const Angle *a, s32 n);
Quat func_0041FB08(Track *t);
Quat func_0048D530(const Quat *a, const Quat *b);
Quat *func_00422380(Quat *q, const Angle *a);
f32 func_00420F00(const Angle *a, f32 base);
}
static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline f32 clampa(const Angle &v, const f32 &lo, const f32 &hi) { f32 r = v.a; __asm__("max.s %0, %0, %1" : "+f"(r) : "f"(lo)); __asm__("min.s %0, %0, %1" : "+f"(r) : "f"(hi)); return r; }
static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline Vec normalized(const Vec &v) { Vec r(v); r *= rsqrt(r.lengthSq()); return r; }
static inline Vec operator*(const Mat3 &m, const Vec &v) { Vec r; func_00489300(&r, &m, &v); return r; }
static inline f32 dot(const Vec &a, const Vec &b) { f32 bx = b.x, ax = a.x, by = b.y, ay = a.y, bz = b.z, az = a.z; return ax * bx + ay * by + az * bz; }
static inline void turn(Quat *q, const Vec &axis, const Angle &a) { func_004878C0(q, &axis, a.a); }
static inline s32 geti(const s32 &v) { return v; }
#define PI 0x1.921fb4p+1f
#define PI_2 0x1.921fb4p+0f
#define LIM 0x1.41b2f4p+0f
static inline f32 limit(f32 v, f32 lo, f32 hi) { if (hi < v) return hi; if (v < lo) return lo; return v; }


static inline Vec operator*(const Vec &a, f32 s) { Vec r(a); r *= s; return r; }
static inline Quat conj(const Quat &q) { const f32 &qx = q.x, &qy = q.y, &qz = q.z, &qw = q.w; Quat r(-qx, -qy, -qz, qw); return r; }
static inline Quat operator*(const Quat &a, const Quat &b) { return func_0048D530(&a, &b); }
struct F { f32 v; }; static inline F mk(f32 x) { F r; r.v = x; return r; } static inline f32 cl(const F &v, f32 lo, f32 hi) { f32 r = v.v; __asm__("max.s %0, %0, %1" : "+f"(r) : "f"(lo)); __asm__("min.s %0, %0, %1" : "+f"(r) : "f"(hi)); return r; }static inline Quat assign(Quat &dst, const Quat &src) { dst = src; return dst; }
static inline f32 wrap(const Angle &a, f32 base) { return func_00420F00(&a, base); }

struct Grip; struct Debug;
extern "C" s32 func_0041EFE0

(Self *self, Body *b, Grip *unused, const Vec *target, Result *out, Debug *debug) {
    Result local;
    if (out == 0) out = &local;
    b->head.pos = func_0041B898(&b->neck);
    b->head.rot = b->neck.rot;
    b->eye.pos = func_0041B898(&b->head);
    if (target) {
        Vec d = *target - b->eye.pos;
        f32 lenSq = d.lengthSq();
        if (lenSq != 0.0f) {
            d = d * rsqrt(lenSq);
            self->blend = cl(mk(dot(d, func_0041B9E0(&b->head)) * 0.5f + 0.5f), 0.0f, 1.0f);
        }
    }
    Quat q = b->head.rot;
    Vec axis = -func_00421D50(&b->neck.rot);
    turn(&q, axis, Angle((self->blend - 0.5f) * 0.25f * PI));
    b->head.rot = q;
    b->eye.pos = func_0041B898(&b->head);    if (target) {
        Vec d = *target - b->eye.pos;
        f32 lenSq = d.lengthSq();
        if (lenSq != 0.0f) {
            Quat inv = conj(b->head.rot);
            d = Numerical_Math__Quaternion__rotate(&inv, &d);
            d = d * rsqrt(lenSq);
            Vec fwd;
            out->pad0 = func_0041FC00(&self->track, &d, &fwd, self->f70);
            Vec up;
            up = Numerical_Math__Quaternion__rotate(&inv, &self->v90);            func_0041FEA0(&self->track, &up, &fwd, self->f68, self->f6C);
        }
    } else {
        Quat inv = b->head.rot;
        Quat t = inv;
        func_00422380(&t, &Angle(-self->f64));
        Vec fwd = func_00421DC0(&t);
        Quat cj = conj(inv);
        Mat3 m;
        func_00421C58(&m, &cj);
        func_00489300((Vec *)&cj, &m, &self->v90);
        func_0041FEA0(&self->track, (Vec *)&cj, &fwd, self->f68, self->f6C);    }
    Angle da(self->track.value());

    da -= Angle(self->f64);    func_0041FA68(&self->track, &Angle(da), 1);
    b->setEyeRot(b->head.rot, func_0041FB08(&self->track));    if (self->fD4 == 0) {
        Angle roll(wrap(Angle(self->track.f7C), -PI_2));
        turn(&q, func_0041B9E0(&b->head), Angle(roll));
        b->head.rot = q;
    }
    return 1;
}
