/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Steps a channel's flip state machine (state behind func_00385F70: 0 -> 3 -> 6 -> 9 -> 0) with the same
 * {acc, *vel, *pos} spring as func_00413FC8. State 0 waits for the input (func_003446A8) to pass 0.75; state 3
 * springs the primary value (k 100, d 20) towards 1.5 until it reaches 1.0; state 6 drives a second value with a
 * softer spring (k 16, d 8, speed clamped to pi/2) towards (x - 0.75) * 4 * -ANG until it turns positive; state 9
 * springs the primary value back towards -0.5 until it drops below 0. Afterwards three outputs are cleared and the
 * output angle is derived from the primary value (or, once it is at 1.0, from the second value). The -ANG local and
 * the function-level 'goal' keep the original's float register homes. */
typedef int s32;
typedef float f32;
#define ANG 0x1.0c152p-1f
#define LIM 0x1.921fb4p+0f

struct Obj {
    s32 p0;
    char pad4[4];
    s32 p8;
    s32 pC;
    char pad10[8];
    s32 p18;
    char pad1c[0x110 - 0x1c];
    f32 dt;
};

struct Spring {
    f32 acc;
    f32 *vel;
    f32 *pos;
    void init(f32 *v, f32 *p, f32 a) { acc = a; vel = v; pos = p; }
    void move(f32 target, f32 dt) {
        acc += (target - *pos) * 100.0f;
        acc -= *vel * 20.0f;
        *vel += acc * dt;
        *pos += *vel * dt;
        acc = 0.0f;
    }
    void run(f32 target, f32 dt) {
        f32 *vl = vel;
        f32 *ps = pos;
        acc += (target - *ps) * 16.0f;
        acc -= *vl * 8.0f;
        f32 v = *vl + acc * dt;
        *vl = v;
        f32 lim = LIM;
        if (v * v > 2.4674008f) {
            if (v > 0.0f) {
                *vl = lim;
            } else {
                *vl = -lim;
            }
        }
        *pos += *vel * dt;
        acc = 0.0f;
    }
};

extern "C" f32 *func_00385B48(s32);
extern "C" s32 *func_00385B58(s32);
extern "C" f32 *func_00385B68(s32);
extern "C" s32 *func_00385B98(s32);
extern "C" f32 *func_00385D98(s32);
extern "C" f32 *func_00385E18(s32);
extern "C" s32 func_00385F00(s32);
extern "C" s32 *func_00385F70(s32);
extern "C" f32 *func_00386248(s32);
extern "C" f32 *func_00386548(s32);
extern "C" f32 func_003446A8(s32);

extern "C" void func_00414130(Obj *o) {
    f32 k = -ANG;
    f32 goal;
    Spring a;
    f32 *v0 = func_00386548(o->p8);
    a.init(v0, func_00385E18(o->p0), 0.0f);
    f32 x = func_003446A8(o->p18);
    f32 target = (x - 0.75f) * 4.0f * k;
    switch (func_00385F00(o->pC)) {
    case 0:
        a.acc = 0.0f;
        *a.vel = 0.0f;
        *a.pos = 0.0f;
        if (0.75f < x) {
            *func_00385F70(o->pC) = 3;
        }
        break;
    case 3:
        goal = 1.5f;
        a.move(goal, o->dt);
        if (1.0f <= *a.pos) {
            *a.vel = 0.0f;
            *a.pos = 1.0f;
            *func_00385F70(o->pC) = 6;
        }
        break;
    case 6: {
        Spring d;
        Spring *s = &d;
        f32 *vel = func_00386248(o->p8);
        f32 *pos = func_00385B68(o->p0);
        s->init(vel, pos, 0.0f);
        s->run(target, o->dt);
        if (0.0f < *func_00385B68(o->p0)) {
            s->acc = 0.0f;
            *d.vel = 0.0f;
            *d.pos = 0.0f;
            *func_00385F70(o->pC) = 9;
        }
        break;
    }
    case 9:
        goal = -0.5f;
        a.move(goal, o->dt);
        if (*a.pos < 0.0f) {
            a.acc = 0.0f;
            *a.vel = 0.0f;
            *a.pos = 0.0f;
            *func_00385F70(o->pC) = 0;
        }
        break;
    }
    *func_00385B98(o->p0) = 0;
    *func_00385B48(o->p0) = 0;
    *func_00385B58(o->p0) = 0;
    if (1.0f <= *a.pos) {
        f32 p = *func_00385B68(o->p0) / k;
        *func_00385D98(o->p0) = p * (-2.0f * ANG) - (1.0f - p) * LIM;
    } else {
        *func_00385D98(o->p0) = *a.pos * (-2.0f * ANG);
    }
}
