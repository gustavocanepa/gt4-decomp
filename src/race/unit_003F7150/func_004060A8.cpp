/* compiler: ee-gcc2.96-nsa-nogcse */
/*
 * Driver posture: speed-dependent sway of one posture value (race unit 0x3F7150, same object as
 * func_00406388: pose handle at +0, frame handle at +8, timestep at +0x110).
 *
 * The sway is a damped spring on a value/velocity pair reached through the handles' accessors
 * (func_00385D38 = value, func_003864C8 = velocity). Its driving force mixes a random jitter
 * scaled by speed (0..100 km/h, given in m/s), the sine/cosine of the current value as an angle,
 * and a pull back to 0.5; below 5 km/h the velocity is damped five times harder. The value is
 * kept in [0, 1], bouncing the velocity back at a fifth of its speed at either end.
 *
 * What decides the code: the spring as a small local struct (force in memory at sp+0, the two
 * accessor pointers spilled beside it) built from both accessor results; the random term as an
 * inline lerp `(hi - lo) * r + lo`; the zero the force is cleared with declared late, so its
 * saved FPR ($f23) outranks the speed's ($f24); the clear in its own block, which keeps the
 * limit's 0.0 ($f20) above the accessor call. The nsa-nogcse profile keeps that zero in a
 * register for the force stores (swc1) instead of `sw $zero`.
 */
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;

static inline f32 abs_s(f32 a)
{
    f32 r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

struct Obj {
    void *pose;
    char pad4[4];
    void *frame;
    char padC[0xF8 - 0xC];
    f32 speed;            /* 0xF8, m/s */
    char padFC[0x110 - 0xFC];
    f32 dt;               /* 0x110 */
};

extern "C" f32 func_00385958(void *pose);
extern "C" f32 *func_00385D38(void *pose);     /* the swayed value */
extern "C" f32 *func_003864C8(void *frame);    /* its velocity */
extern "C" f32 func_0057D1F0(f32);             /* sinf */
extern "C" f32 func_0057D2B8(f32);             /* cosf */

struct Spring {
    Spring(f32 *v, f32 *p, f32 f) : force(f), vel(v), pos(p) {}
    f32 force;
    f32 *vel;
    f32 *pos;
    void step(f32 damping, f32 dt)
    {
        force -= *vel * damping;
        *vel += force * dt;
        *pos += *vel * dt;
    }
};

/* uniform in [lo, hi) from the caller's linear congruential seed */
static inline f32 frand(u32 *seed, f32 lo, f32 hi)
{
    *seed = (u32)((u64)*seed * 0x0900D309 + 1);
    return (hi - lo) * ((f32)*seed * 0x1p-32f) + lo;
}

extern "C" void func_004060A8(Obj *o, u32 *seed)
{
    f32 *speed = &o->speed;
    f32 v = abs_s(*speed);
    f32 t = v / 0x1.bc71c6p+4f;                 /* 100 km/h */
    if (t > 1.0f) t = 1.0f;
    t *= frand(seed, -0.75f, 0.75f);
    f32 a = (func_00385958(o->pose) - 0.5f) * 0x1.921fb4p+1f;   /* pi */
    Spring s(func_003864C8(o->frame), func_00385D38(o->pose), 0.0f);
    f32 w = -*speed * 100.0f;
    f32 x = t * w + w;
    x *= func_0057D1F0(a);
    x -= func_0057D2B8(a) * 450.0f;
    f32 zero = 0.0f;
    s.force += x;
    s.force += (0.5f - *s.pos) * 0.25f;
    if (v < 0x1.638e38p+0f) s.step(5.0f, o->dt);   /* 5 km/h */
    else s.step(1.0f, o->dt);
    do { s.force = zero; } while (0);

    f32 lim = 0.0f;
    if (!(*func_00385D38(o->pose) < lim)) {
        lim = 1.0f;
        if (!(lim < *func_00385D38(o->pose))) return;
    }
    *func_00385D38(o->pose) = lim;
    *func_003864C8(o->frame) *= -0x1.999998p-3f;    /* -0.2 */
}
