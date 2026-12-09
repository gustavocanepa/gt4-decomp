/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Advances the steering springs of a car controller (same helpers as func_004043C8: spring/friction/fix on a
 * {force, *velocity, *position} triple). First the yaw from func_00344888 is turned into a steering target with
 * the sincos/atan2 helpers (gravity 9.8 against -w->force) and two quick springs (k 100, d 20, |v| <= 0.314) move
 * the primary angle to that target (clamped to +-limit) and a second angle to target+yaw (clamped to +-20 deg).
 * Then the input force is limited to dt*1000 per call with the excess carried over in a remainder capped at
 * +-500 (func_00386348); the function returns 1 when the limit was hit. The force drives a main axis (stiffness
 * 90, softened to 0.375 with damping 20*sqrt(0.375)*1.05 when w->heavy is set, clamped to +-limit) and a tilt
 * axis held to +-5 deg. Finally the value behind func_00385C88 is moved towards a target picked by |yaw| (0.375 at
 * 0 to 1.0 at 45 deg) at a rate picked by the gain-scaled difference of two func_003856A8 values (0.5 to 5.0).
 * min.s/max.s/abs.s/sqrt.s are inline asm helpers because the original used those instructions; the line
 * constants fold the way the EE compiler rounds (towards zero) only from this form with a decimal pi/4. */
struct W {
    int a0;
    int a4;
    int a8;
    char padC[0xC];
    void *a18;
    char pad1C[0xE4];
    float force;
    int pad104[3];
    float dt;
    float gain;
    int pad118;
    int heavy;
};
extern "C" float func_00344888(void *, float);
extern "C" float func_003856A8(int);
extern "C" float *func_00385AE0(int);
extern "C" float *func_00385AF8(int);
extern "C" float *func_00385C88(int);
extern "C" float *func_00385C98(int);
extern "C" float *func_003861C0(int);
extern "C" float *func_003861D8(int);
extern "C" float *func_00386348(int);
extern "C" float *func_003864D8(int);
extern "C" float *func_003864E8(int);
extern "C" float *func_003864F8(int);
extern "C" float func_0057D118(float, float);
extern "C" void func_0057D8A0(float *, float *, float);

struct St { float acc; float *vel; float *pos; };

/* y = a * x + b through (x0, y0) and (x1, y1) */
struct Line {
    float a, b;
    Line(float x0, float y0, float x1, float y1) {
        float d = 1.0f / (x1 - x0);
        a = (y1 - y0) * d;
        b = (y0 * x1 - y1 * x0) * d;
    }
    float at(float x) const { return a * x + b; }
};

static inline float minimum(float a, float b) { float r; asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float maximum(float a, float b) { float r; asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float abs_s(float x) { float r; asm("abs.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline float sqrt_s(float x) { float r; asm("sqrt.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline float clamp(const float &v, float lo, float hi) { return minimum(maximum(v, lo), hi); }
static inline float clampRef(float v, const float &lo, const float &hi) { return minimum(maximum(v, lo), hi); }

static inline void friction(St *s, float f) {
    float a = s->acc;
    if (a * a < f * f) s->acc = 0.0f;
    else s->acc = a > 0.0f ? a - f : a + f;
}
static inline void advance(St *s, float dt) {
    *s->pos += *s->vel * dt;
    s->acc = 0.0f;
}
static inline void spring(St *s, float target, float k, float d, float dt, float vmax) {
    s->acc += (target - *s->pos) * k;
    s->acc -= *s->vel * d;
    *s->vel += s->acc * dt;
    float v = *s->vel;
    if (v * v > vmax * vmax) { if (v > 0.0f) *s->vel = vmax; else *s->vel = -vmax; }
    advance(s, dt);
}
/* the same spring with the velocity and position pointers the caller already holds */
static inline void springAt(St *s, float *vel, float *pos, float target, float k, float d, float dt, float vmax) {
    s->acc += (target - *pos) * k;
    s->acc -= *vel * d;
    *vel += s->acc * dt;
    float v = *vel;
    if (v * v > vmax * vmax) { if (v > 0.0f) *vel = vmax; else *vel = -vmax; }
    advance(s, dt);
}
static inline void fix(St *s, float p) { s->acc = 0.0f; *s->vel = 0.0f; *s->pos = p; }

extern "C" int func_00404890(W *w, float limit) {
    int result = 0;
    float zero = 0.0f;
    const float &inputForce = w->force;
    float lower = -limit;
    float yaw = func_00344888(w->a18, zero);
    float absYaw = abs_s(yaw);
    {
        St primary;
        float *velocityRef = func_003864E8(w->a8);
        float *positionRef = func_003864D8(w->a8);
        primary.vel = velocityRef; primary.pos = positionRef; primary.acc = zero;
        float s, c;
        func_0057D8A0(&s, &c, yaw);
        float g = -inputForce;
        float steer = func_0057D118(-(g * c + s * 0x1.399998p+3f), -(g * s + c * -0x1.399998p+3f));
        spring(&primary, clamp(steer, lower, limit), 100.0f, 20.0f, w->dt, 0x1.41b2f4p-2f);
        St secondary;
        St *secondaryRef = &secondary;
        velocityRef = func_003864F8(w->a8);
        positionRef = func_00385C98(w->a0);
        secondaryRef->acc = zero; secondary.vel = velocityRef; secondary.pos = positionRef;
        springAt(secondaryRef, velocityRef, positionRef, clamp(steer + yaw, -0x1.657182p-2f, 0x1.657182p-2f),
                 100.0f, 20.0f, w->dt, 0x1.41b2f4p-2f);
    }

    float damping = 20.0f, stiffness = 0x1.67fffep+6f, carryCap = 500.0f;
    float goal = *func_003864D8(w->a8);
    St secondary, primary;
    St *secondaryRef = &secondary;
    float *velocityRef = func_003861D8(w->a8);
    float *positionRef = func_00385AF8(w->a0);
    secondaryRef->acc = 0.0f; secondary.vel = velocityRef; secondary.pos = positionRef;
    velocityRef = func_003861C0(w->a8);
    positionRef = func_00385AE0(w->a0);
    primary.vel = velocityRef; primary.pos = positionRef; primary.acc = 0.0f;
    func_00385AF8(w->a0);
    float force = -inputForce;
    float forceWithCarry = force + *func_00386348(w->a8);
    float maxForce = w->dt * 1000.0f;
    if (maxForce < forceWithCarry) {
        result = 1;
        *func_00386348(w->a8) = forceWithCarry - maxForce;
        force = maxForce;
        float *carryRef = func_00386348(w->a8);
        *carryRef = minimum(carryCap, *func_00386348(w->a8));
    } else if (forceWithCarry < -maxForce) {
        force = -maxForce;
        result = 1;
        *func_00386348(w->a8) = forceWithCarry + maxForce;
        float *carryRef = func_00386348(w->a8);
        *carryRef = maximum(-carryCap, *func_00386348(w->a8));
    } else {
        force = forceWithCarry;
        *func_00386348(w->a8) = 0.0f;
    }
    secondaryRef->acc += force;
    friction(secondaryRef, 3.0f);
    if (w->heavy) {
        float r = 0.375f;
        spring(&secondary, goal, stiffness * r, damping * (sqrt_s(r) * 0x1.0ccccc0p+0f), w->dt, 0x1.f6a7ap+4f);
    } else {
        spring(&secondary, goal, stiffness, damping, w->dt, 0x1.f6a7ap+4f);
    }
    if (limit < *secondary.pos) fix(&secondary, limit);
    else if (*secondary.pos < lower) fix(&secondary, lower);
    primary.acc += force;
    friction(&primary, 3.0f);
    spring(&primary, 0.0f, stiffness, damping, w->dt, 0x1.f6a7ap+4f);
    float tiltMin = -0x1.657182p-4f, tiltMax = 0x1.657182p-4f;
    if (*primary.pos > tiltMax) fix(&primary, tiltMax);
    else if (*primary.pos < tiltMin) fix(&primary, tiltMin);

    Line byYaw(0.0f, 0.375f, 0.78539816f, 1.0f);
    float lo = 0.375f, hi = 1.0f;
    float target = clampRef(byYaw.at(absYaw), lo, hi);
    float diff = abs_s(func_003856A8(w->a0) - func_003856A8(w->a4)) * w->gain;
    Line byDiff(0.0f, 0.5f, 0.78539816f, 5.0f);
    lo = 0.5f; hi = 5.0f;
    float rate = clampRef(byDiff.at(diff), lo, hi);
    if (*func_00385C88(w->a0) < target) {
        *func_00385C88(w->a0) += rate * w->dt;
        if (target < *func_00385C88(w->a0)) *func_00385C88(w->a0) = target;
    } else {
        *func_00385C88(w->a0) -= rate * w->dt;
        if (*func_00385C88(w->a0) < target) *func_00385C88(w->a0) = target;
    }
    return result;
}
