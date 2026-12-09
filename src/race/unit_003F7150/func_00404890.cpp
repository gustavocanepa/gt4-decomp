/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Inferred: driver posture springs, called by func_00403260 once per frame (race unit 0x3F7150,
 * same object as func_004060A8: pose handles at +0/+4, frame handle at +8, car at +0x18, speed at
 * +0x100, timestep at +0x110). Returns 1 when the lateral drift this frame exceeded its rate cap.
 *
 * - roll: a damped spring towards the lean angle of the apparent gravity (-speed * yaw rate
 *   against 9.8 m/s^2 rotated by the car's yaw), clamped to +-maxAngle;
 * - lean: a spring towards roll + yaw, clamped to +-20 degrees;
 * - drift: the change of the lateral offset, capped at 1000 * dt; the excess is kept in an
 *   accumulator (at most +-500) and fed back next frame;
 * - head and body: springs pushed by the drift (3.0 deadband), the head towards the roll target
 *   (softer when the object's `soft` flag is set), the body towards 0, each kept in its range;
 * - finally a blend value moves towards a goal that grows with |yaw| at a rate that grows with
 *   the difference of the two poses' values, both mapped linearly from [0, pi/4] and clamped.
 *
 * What decides the code: the spring as a small local struct (force in memory, velocity and
 * position as accessor pointers), roll and lean in an inner block so head and body reuse their
 * stack slots, lean driven through the raw accessor results (a store through a Spring member
 * makes the following reads of the frame members reload), the unit's LinearMap(in0, in1, out0,
 * out1) whose folded scale/offset give the curve constants bit for bit, and clampMap's by-value
 * bounds (stored to stack slots and read back through their addresses).
 */
typedef int s32;
typedef float f32;

#define PI_4 0x1.921fb4p-1f
#define PI_9 0x1.657182p-2f     /* 20 degrees */
#define PI_10 0x1.41b2f4p-2f
#define PI_10_SQ 0x1.944244p-4f
#define PI_36 0x1.657182p-4f    /* 5 degrees */
#define PI_X10 0x1.f6a7ap+4f
#define PI_X10_SQ 0x1.ed7aeap+9f

struct Obj {
    void *pose;            /* 0x00 */
    void *pose2;           /* 0x04 */
    void *frame;           /* 0x08 */
    char padC[0x18 - 0xC];
    void *car;             /* 0x18 */
    char pad1C[0x100 - 0x1C];
    f32 speed;             /* 0x100 */
    char pad104[0x110 - 0x104];
    f32 dt;                /* 0x110 */
    f32 gain;              /* 0x114 */
    char pad118[4];
    s32 soft;              /* 0x11C */
};

extern "C" {
f32 func_00344888(void *, f32);
f32 func_003856A8(void *);
f32 *func_00385AE0(void *);
f32 *func_00385AF8(void *);
f32 *func_00385C88(void *);
f32 *func_00385C98(void *);
f32 *func_003861C0(void *);
f32 *func_003861D8(void *);
f32 *func_00386348(void *);
f32 *func_003864D8(void *);
f32 *func_003864E8(void *);
f32 *func_003864F8(void *);
f32 func_0057D118(f32, f32);
void func_0057D8A0(f32 *, f32 *, f32);
}

static inline f32 abs_s(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static inline f32 sqrt_s(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static inline f32 mx(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 mn(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* A damped spring on a value reached through accessor pointers; the force lives in memory. */
struct Spring {
    Spring(f32 *v, f32 *p, f32 f) : force(f), vel(v), pos(p) {}
    f32 force;
    f32 *vel;
    f32 *pos;
    void step(f32 target, f32 k, f32 c, f32 dt, f32 lim, f32 lim2) {
        force += (target - *pos) * k;
        force -= *vel * c;
        *vel += force * dt;
        if (*vel * *vel > lim2) {
            if (*vel > 0.0f) *vel = lim;
            else *vel = -lim;
        }
        *pos += *vel * dt;
        force = 0.0f;
    }
    void track(const f32 &target, f32 lo, f32 hi, f32 k, f32 c, f32 dt, f32 lim, f32 lim2) {
        step(mn(mx(target, lo), hi), k, c, dt, lim, lim2);
    }
    void settle(f32 dt) {
        *pos += *vel * dt;
        force = 0.0f;
    }
    void push(f32 f, f32 band) {
        force += f;
        if (force * force < band * band) force = 0.0f;
        else force = force > 0.0f ? force - band : force + band;
    }
    void stop(f32 at) { force = 0.0f; *vel = 0.0f; *pos = at; }
    void limit(f32 lo, f32 hi) {
        if (*pos > hi) stop(hi);
        else if (*pos < lo) stop(lo);
    }
};

static inline f32 clamp(f32 x, const f32 &lo, const f32 &hi) { return mn(mx(x, lo), hi); }

/* Spring::step, reading the velocity and position through the given pointers. */
static inline void drive(Spring &s, f32 *vel, f32 *pos, f32 target, f32 k, f32 c, f32 dt, f32 lim, f32 lim2) {
    s.force += (target - *pos) * k;
    s.force -= *vel * c;
    *vel += s.force * dt;
    if (*vel * *vel > lim2) {
        if (*vel > 0.0f) *vel = lim;
        else *vel = -lim;
    }
    s.settle(dt);
}

/* maps [in0, in1] linearly onto [out0, out1] */
struct LinearMap {
    f32 scale, offset;
    LinearMap(f32 in0, f32 in1, f32 out0, f32 out1) {
        f32 inv = 1.0f / (in1 - in0);
        scale = (out1 - out0) * inv;
        offset = inv * (in1 * out0 - in0 * out1);
    }
    f32 operator()(f32 v) const { return scale * v + offset; }
};
static inline f32 clampMap(const LinearMap &m, f32 v, f32 lo, f32 hi) { return clamp(m(v), lo, hi); }

extern "C" s32 func_00404890(Obj *o, f32 maxAngle) {
    f32 *speed = &o->speed;
    s32 saturated = 0;
    f32 minAngle = -maxAngle;
    f32 yaw = func_00344888(o->car, 0.0f);
    f32 absYaw = abs_s(yaw);
    {
        Spring roll(func_003864E8(o->frame), func_003864D8(o->frame), 0.0f);
        f32 s, c;
        func_0057D8A0(&s, &c, yaw);
        f32 gx = -*speed;
        f32 ang = func_0057D118(-(gx * c + s * 9.8f), -(gx * s + c * -9.8f));
        roll.track(ang, minAngle, maxAngle, 100.0f, 20.0f, o->dt, PI_10, PI_10_SQ);

        Spring lean(func_003864F8(o->frame), func_00385C98(o->pose), 0.0f);
        drive(lean, lean.vel, lean.pos, mn(mx(ang + yaw, -PI_9), PI_9), 100.0f, 20.0f, o->dt, PI_10, PI_10_SQ);
    }
    f32 c = 20.0f;
    f32 k = 0x1.67fffep+6f; /* 89.99999 */
    f32 cap = 500.0f;
    f32 target = *func_003864D8(o->frame);
    Spring head(func_003861D8(o->frame), func_00385AF8(o->pose), 0.0f);
    Spring body(func_003861C0(o->frame), func_00385AE0(o->pose), 0.0f);
    func_00385AF8(o->pose); /* result unused */
    f32 drift = -*speed;
    f32 want = drift + *func_00386348(o->frame);
    f32 lim = o->dt * 1000.0f;
    if (lim < want) {
        *func_00386348(o->frame) = want - lim;
        drift = lim;
        saturated = 1;
        *func_00386348(o->frame) = mn(cap, *func_00386348(o->frame));
    } else if (want < -lim) {
        drift = -lim;
        saturated = 1;
        *func_00386348(o->frame) = want + lim;
        *func_00386348(o->frame) = mx(-cap, *func_00386348(o->frame));
    } else {
        drift = want;
        *func_00386348(o->frame) = 0.0f;
    }
    head.push(drift, 3.0f);
    if (o->soft)
        head.step(target, k * 0.375f, c * (sqrt_s(0.375f) * 1.05f), o->dt, PI_X10, PI_X10_SQ);
    else
        head.step(target, k, c, o->dt, PI_X10, PI_X10_SQ);
    head.limit(minAngle, maxAngle);

    body.push(drift, 3.0f);
    body.step(0.0f, k, c, o->dt, PI_X10, PI_X10_SQ);
    body.limit(-PI_36, PI_36);

    LinearMap m1(0.0f, PI_4, 0.375f, 1.0f);
    f32 goal = clampMap(m1, absYaw, 0.375f, 1.0f);
    f32 diff = abs_s(func_003856A8(o->pose) - func_003856A8(o->pose2)) * o->gain;
    LinearMap m2(0.0f, PI_4, 0.5f, 5.0f);
    f32 rate = clampMap(m2, diff, 0.5f, 5.0f);
    if (*func_00385C88(o->pose) < goal) {
        *func_00385C88(o->pose) += rate * o->dt;
        if (goal < *func_00385C88(o->pose)) *func_00385C88(o->pose) = goal;
    } else {
        *func_00385C88(o->pose) -= rate * o->dt;
        if (*func_00385C88(o->pose) < goal) *func_00385C88(o->pose) = goal;
    }
    return saturated;
}
