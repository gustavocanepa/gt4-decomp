/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;

struct St { f32 acc; f32 *vel; f32 *pos; };

extern "C" void *DRIVERSUPPORT_NAME__GetMotoristDynamicParameter(void);
extern "C" f32 engine__readFloatAt0x20(void *);
extern "C" f32 engine__readFloatAt0x24(void *);
extern "C" f32 engine__readFloatAt0x28(void *);
extern "C" f32 engine__readFloatAt0x2C(void *);
extern "C" f32 engine__readFloatAt0x34_0044F920(void *);
extern "C" f32 engine__returnFloatBits0x40400000(void *);
extern "C" f32 engine__returnFloatBits0x3F490FDA(void *);
extern "C" f32 engine__returnFloatBits0x3D0EFA35(void *);
extern "C" void func_00411EB0(s32, s32, s32, s32, s32, f32 *, f32 *) throw();

static inline f32 absf(f32 x) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline void *param() { return DRIVERSUPPORT_NAME__GetMotoristDynamicParameter(); }

static inline void init(St *s, f32 *v, f32 *p) { s->acc = 0.0f; s->vel = v; s->pos = p; }
static inline void fix(St *s, f32 a, f32 v, f32 p) { s->acc = a; *s->vel = v; *s->pos = p; }
static inline void integrate(St *s, f32 dt, f32 max) {
    *s->vel += s->acc * dt;
    if (max * max < *s->vel * *s->vel) {
        if (0.0f < *s->vel) *s->vel = max;
        else *s->vel = -max;
    }
    *s->pos += *s->vel * dt;
    s->acc = 0.0f;
}
static inline void push(St *s, f32 a) { s->acc += a; }
static inline void halt(St *s, f32 v, f32 p) { *s->vel = v; *s->pos = p; }
static inline void snap(St *s, f32 x, f32 *t) { fix(s, 0.0f, 0.0f, x); *t = 0.0f; }
static inline void step(St *s, f32 dt, f32 d, f32 max) { s->acc -= *s->vel * d; integrate(s, dt, max); }

extern "C" s32 func_00411628(s32 k0, s32 k1, s32 k2, s32 k3, s32 gear, f32 dt, f32 *x, f32 *y, f32 *vx, f32 *const vy,
                             f32 *const timer, f32 *const targetX, f32 *const targetY) {
    f32 gx, gy;
    St sx, sy;
    f32 damp = 0.0f;
    if (!(absf(*y) < 0.75f)) damp = engine__returnFloatBits0x40400000(param());
    func_00411EB0(k0, k1, k2, k3, gear, &gx, &gy);
    init(&sx, vx, x);
    init(&sy, vy, y);
    *targetX = 0.0f;
    *targetY = 0.0f;
    f32 dx = gx - *x;
    f32 dy = gy - *y;
    if (*x == gx) {
        if (0.0f < dy) *targetX = -engine__returnFloatBits0x3F490FDA(param());
        else if (dy < 0.0f) *targetX = engine__returnFloatBits0x3F490FDA(param());
    } else if (*y == 0.0f) {
        if (0.0f < dx) *targetY = -engine__returnFloatBits0x3D0EFA35(param());
        else if (dx < 0.0f) *targetY = engine__returnFloatBits0x3D0EFA35(param());
    } else {
        if (0.0f < *y) *targetX = engine__returnFloatBits0x3F490FDA(param());
        else if (*y < 0.0f) *targetX = -engine__returnFloatBits0x3F490FDA(param());
    }
    if (*x == gx && *y == gy) {
        *timer = 0.0f;
        return 1;
    }
    if (*timer < 1.0f) {
        *timer += engine__readFloatAt0x34_0044F920(param()) * dt;
    } else if (*x == gx) {
        if (0.0f < dy) {
            push(&sy, engine__readFloatAt0x2C(param()));
            step(&sy, dt, damp, engine__readFloatAt0x24(param()));
            if (gy <= *y) {
                snap(&sy, gy, timer);
                return 1;
            }
            if (*y < -1.0f) fix(&sy, 0.0f, 0.0f, -1.0f);
        } else if (dy < 0.0f) {
            push(&sy, -engine__readFloatAt0x2C(param()));
            step(&sy, dt, damp, engine__readFloatAt0x24(param()));
            if (*y <= gy) {
                snap(&sy, gy, timer);
                return 1;
            }
            if (1.0f < *y) fix(&sy, 0.0f, 0.0f, 1.0f);
        }
    } else if (*y == 0.0f) {
        if (0.0f < dx) {
            push(&sx, engine__readFloatAt0x28(param()));
            integrate(&sx, dt, engine__readFloatAt0x20(param()));
            if (gx <= *x) {
                halt(&sx, 0.0f, gx);
            } else if (*x < -2.0f) fix(&sx, 0.0f, 0.0f, -2.0f);
        } else if (dx < 0.0f) {
            push(&sx, -engine__readFloatAt0x28(param()));
            integrate(&sx, dt, engine__readFloatAt0x20(param()));
            if (*x <= gx) {
                halt(&sx, 0.0f, gx);
            } else if (2.0f < *x) fix(&sx, 0.0f, 0.0f, 2.0f);
        }
    } else if (0.0f < *y) {
        push(&sy, -engine__readFloatAt0x2C(param()));
        step(&sy, dt, damp, engine__readFloatAt0x24(param()));
        if (*y < 0.0f) {
            halt(&sy, 0.0f, 0.0f);
        } else if (1.0f < *y) fix(&sy, 0.0f, 0.0f, 1.0f);
    } else {
        push(&sy, engine__readFloatAt0x2C(param()));
        step(&sy, dt, damp, engine__readFloatAt0x24(param()));
        if (0.0f < *y) {
            halt(&sy, 0.0f, 0.0f);
        } else if (*y < -1.0f) fix(&sy, 0.0f, 0.0f, -1.0f);
    }
    return 0;
}
