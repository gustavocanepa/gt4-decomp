/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "course_scene.h"
/* Per-frame update of a chase camera following a car (Holder +0x10 -> car, its body at +0x18).
 * Advances the blend timer at +0x184 and the two shake filters (+0x20C/+0x21C), turns the
 * elapsed fraction into an eased blend u (slow mode below speed 0.3 uses the curve at +0x1D8,
 * mode 2 uses the fixed value at +0x19C), lerps the look point (+0x1BC -> +0x1C8) and the eye
 * point (+0x1A0 -> +0x1AC) by u and the roll angle (+0x208 -> +0x204). The orbit angle is wrapped
 * through func_00381428 per quadrant. probe() rotates the look point about the car, tests the
 * segment from the car for walls (bump +0x22C = 1.4 on a hit) and lifts the eye to the floor
 * height + 0.2 (or keeps the stored height +0x1B8 when there is no floor), then rotates the look
 * point and records the wall flag in byte 4 of the status word at +0x188. Finally the distance,
 * yaw and pitch (clamped to +-40) between eye and look are pushed to the view (func_004A7xxx),
 * shake is applied in modes 1-2, and the camera fields +0x28..+0x54 and +0xEC are written.
 * Always returns 1. The roll name is inferred: func_00380E48 draws +0x204/+0x208 from -20..20 like the
 * roll in func_003834A0, func_003837C0 hands its roll to func_004A79D8, and func_00379818 blends +0x54
 * as an angle. `level` is first the 1.0 given to
 * func_00384928 as its spring gain and then the roll. */
#include "types.h"

static inline float sqrt_s(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

struct V3 {
    f32 v[3];
    f32 &X() { return v[0]; }
    f32 &Y() { return v[1]; }
    f32 &Z() { return v[2]; }
    f32 &operator[](s32 i) { return v[i]; }
};
static inline void scale(V3 *p, f32 t) { p->X() *= t; p->Y() *= t; p->Z() *= t; }
static inline void setv(V3 &v, f32 x, f32 y, f32 z) { v.X() = x; v.Y() = y; v.Z() = z; }

struct Rot {
    s32 type;
    f32 ang;
    V3 v;
    char pad[0xC];
};

struct Filter { f32 v[4]; };

struct Cam {
    char pad0[0x8];
    f32 dist;               /* 0x08 */
    f32 fov;                /* 0x0C */
    char pad10[0x18];
    V3 target;              /* 0x28 */
    char pad34[0x4];
    f32 roll;               /* 0x38 */
    f32 rollSpeed;          /* 0x3C */
    V3 offset;              /* 0x40 */
    f32 yaw;                /* 0x4C */
    f32 pitch;              /* 0x50 */
    f32 viewRoll;           /* 0x54 */
    char pad58[0x94];
    s32 flags;              /* 0xEC */
    char padF0[0x10];
    char view[0x80];        /* 0x100 */
    void *rng;              /* 0x180: random generator, passed to func_00578598 */
    s32 timer;              /* 0x184 */
    union {
        f32 duration;       /* 0x188 */
        u64 status;         /* 0x188: byte 4 wall hit, byte 5 floor flag */
    };
    CourseScene *course;    /* 0x190 */
    s32 floorInfo;          /* 0x194 */
    s32 mode;               /* 0x198 */
    f32 fixedT;             /* 0x19C */
    V3 eyeFrom;             /* 0x1A0 */
    V3 eyeTo;               /* 0x1AC */
    f32 eyeY;               /* 0x1B8 */
    V3 lookFrom;            /* 0x1BC */
    V3 lookTo;              /* 0x1C8 */
    f32 easeLen;            /* 0x1D4 */
    char curve[0x10];       /* 0x1D8 */
    f32 speed;              /* 0x1E8 */
    f32 angle;              /* 0x1EC */
    f32 angleRange;         /* 0x1F0 */
    f32 angleScale;         /* 0x1F4 */
    char pad1F8[0x4];
    f32 heading;            /* 0x1FC */
    f32 baseFov;            /* 0x200 */
    f32 rollTo;             /* 0x204 */
    f32 rollFrom;           /* 0x208 */
    Filter shakeX;          /* 0x20C */
    Filter shakeY;          /* 0x21C */
    f32 bump;               /* 0x22C */
    f32 bump2;              /* 0x230 */
};

struct Body { char pad[0x5AC]; s32 surface; };
struct Car { char pad[0x18]; Body *body; };
struct Holder { char pad[0x10]; Car *car; };

extern "C" void func_0036F710(void *, f32, f32, f32, f32);
extern "C" s32 func_0036EC60(s32);
extern "C" void func_00384928(Filter *, void *, f32, f32);
extern "C" f32 func_0036F7D8(void *, f32);
extern "C" f32 func_0036F778(void *, f32);
extern "C" void func_005F5040(const V3 *, V3 *);
extern "C" V3 *func_005F5268(V3 *, const V3 *);
extern "C" V3 *func_005F5230(V3 *, const V3 *);
extern "C" f32 func_005F5010(const V3 *);
extern "C" f32 func_0036EAD8(f32);
extern "C" f32 func_00381428(f32);
extern "C" void func_003FCE70(Rot *);
extern "C" void func_003FCEA8(Rot *, V3 *, Body *, f32);
extern "C" f32 func_00344798(Body *, f32);
extern "C" f32 func_003447F8(Body *, f32);
extern "C" f32 func_00344828(Body *, f32);
extern "C" s32 func_003FE7B0(CourseScene *, V3 *, V3 *, V3 *, s32 *, f32);
extern "C" f32 func_003FE358(CourseScene *, V3 *, s32 *);
extern "C" f32 func_0036EA98(const V3 *);
extern "C" f32 func_0036EA50(const V3 *);
extern "C" void func_004A0690(void);
extern "C" void func_004A53F8(void);
extern "C" void func_004A7454(void);
extern "C" f32 func_00384A20(Filter *);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A79D8(f32);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7550(void *);
extern "C" void func_004A5400(void);
extern "C" s32 func_004A06F0(void);

static inline void lerp(V3 &out, const V3 &from, const V3 &to, f32 t) { func_005F5040(&from, &out); func_005F5268(&out, &to); scale(&out, t); func_005F5230(&out, &to); }

static inline void probe(Cam *self, Body *car, f32 ang, V3 &eye, V3 &look, V3 &hit, V3 &out, V3 &tmp)
{
    Rot rot;
    V3 &axis = rot.v;
    s32 info;
    func_003FCE70(&rot);
    rot.ang = ang;
    rot.type = 2;
    setv(axis, 0.0f, eye[1], eye[2]);
    func_005F5040(&look, &tmp);
    func_003FCEA8(&rot, &tmp, car, 0.0f);
    setv(hit, func_00344798(car, 0.0f), func_003447F8(car, 0.0f), func_00344828(car, 0.0f));
    info = car->surface;
    s32 wall = func_003FE7B0(self->course, &hit, &tmp, &out, &info, 0.15f);
    if (wall != 0) self->bump = 1.4f;
    info = -1;
    f32 floor = func_003FE358(self->course, &out, &info) + 0.2f;
    func_005F5040(&out, &eye);
    if (info >= 0) {
        if (eye[1] < floor) eye[1] = floor;
    } else {
        eye[1] = self->eyeY;
    }

    func_003FCE70(&rot);
    rot.type = 2;
    func_005F5040(&look, &tmp);
    func_003FCEA8(&rot, &tmp, car, 0.0f);
    func_005F5040(&tmp, &look);
    u64 wallBits = (u64)(wall & 0xFF) << 32;
    u64 rest = self->status & ~(0xFFULL << 32);
    self->eyeY = eye[1];
    self->floorInfo = info;
    self->status = rest | wallBits;
}

extern "C" s32 func_003814A0(Cam *self, void *a1, void *a2, Holder *h) {
    Car *hc = h->car;
    if (hc == 0) return 1;
    Body *car = hc->body;
    f32 level = 1.0f;
    f32 zero = 0.0f;
    bool slow = self->speed < 0.3f;
    V3 eye;
    V3 look;
    char ease[0x20];
    V3 hit;
    V3 tmp;
    V3 out;

    self->bump = zero;
    self->bump2 = zero;
    func_0036F710(ease, 0.1f, self->easeLen, 1.0f, 0.01f);
    self->timer = func_0036EC60(self->timer);
    f32 fov = self->baseFov;
    void *rng = self->rng;
    func_00384928(&self->shakeX, rng, level, 0.1f);
    func_00384928(&self->shakeY, rng, level, 0.1f);

    f32 t = (f32)self->timer / self->duration;
    if (t <= zero) t = zero;
    if (1.0f <= t) t = 1.0f;
    t = 1.0f - t;
    if (slow) t = func_0036F7D8(self->curve, t);
    if (self->mode == 2) t = self->fixedT;
    f32 u = 1.0f - func_0036F778(ease, 1.0f - t);
    if (slow) t = u;
    level = self->rollFrom + (self->rollTo - self->rollFrom) * u;

    lerp(look, self->lookFrom, self->lookTo, u);
    func_005F5040(&self->eyeFrom, &eye);
    func_005F5268(&eye, &self->eyeTo);
    eye[0] *= u; eye[1] *= u; eye[2] *= u;
    func_005F5230(&eye, &self->eyeTo);

    f32 ang = self->angle + t * self->angleRange * self->angleScale;
    ang = func_0036EAD8(ang + self->heading);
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
    ang = func_0036EAD8(ang - self->heading);

    probe(self, car, ang, eye, look, hit, out, tmp);

    func_005F5040(&look, &hit);
    func_005F5268(&hit, &eye);
    f32 len = sqrt_s(func_005F5010(&hit));
    f32 yaw = func_0036EA98(&hit);
    f32 pitch = func_0036EA50(&hit);
    if (pitch <= -40.0f) pitch = -40.0f;
    if (40.0f <= pitch) pitch = 40.0f;
    self->status &= ~(0xFFULL << 40);
    self->dist = len;
    self->fov = fov;

    func_004A0690();
    func_004A53F8();
    func_004A7454();
    switch (self->mode) {
    case 1:
    case 2:
        func_004A7988(func_00384A20(&self->shakeX) * fov / 20.0f);
        func_004A79B0(func_00384A20(&self->shakeY) * fov / 20.0f);
        break;
    }
    func_004A79D8(level);
    func_004A7988(pitch);
    func_004A79B0(yaw);
    func_004A7844(-eye[0], -eye[1], -eye[2]);
    func_004A7550(self->view);
    func_004A5400();
    func_004A06F0();

    self->pitch = pitch;
    self->viewRoll = level;
    setv(self->offset, 0.0f, -eye[1], -eye[2]);
    self->yaw = yaw;
    setv(self->offset, -look.X(), -look.Y(), -look.Z());
    self->roll = 0.0f;
    self->rollSpeed = 0.0f;
    self->target[0] = -func_00344798(car, 0.0f);
    self->target[1] = -func_003447F8(car, 0.0f);
    self->target[2] = -func_00344828(car, 0.0f);
    self->flags = 0x4000;
    return 1;
}
