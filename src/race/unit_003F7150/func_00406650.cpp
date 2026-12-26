/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Updates two steering-assist springs of a car controller (same {acc, *vel, *pos} spring as func_004043C8). The
 * smaller of the two |yaw| values (func_003857A8/7C0) is mapped linearly from [pi/4, 0] to [0, pi/2] with the
 * race-camera Map (clamped to its output range), passed through func_0057D2B8 and scaled, and a stiff spring (k 100,
 * d 20) drives the first value towards it. When func_00402270 reports mode 3, two more springs (k 64, d 16) follow
 * targets picked by which of two blend values is inside [0.1, 0.9], and the results feed two outputs.
 * The map ends come from maxOf() on literals so they are computed at run time like retail's, and every float
 * literal is a hex float because the decimal forms round 1 ulp low in this compiler. */
struct W {
    int a0;
    int a4;
    int a8;
    int aC;
    int *a10;
    int a14;
    char pad18[0x110 - 0x18];
    float dt;
};
extern "C" float func_003857A8(int);
extern "C" float func_003857C0(int);
extern "C" float func_0057D2B8(float);
extern "C" float *func_003865B8(int);
extern "C" float *func_003865A8(int);
extern "C" float *func_00385D48(int);
extern "C" int func_00402270(void *, int *);
extern "C" float *func_003865D8(int);
extern "C" float *func_003865C8(int);
extern "C" float *func_00386518(int);
extern "C" float *func_00385DB8(int);
extern "C" float *func_00385B48(int);
extern "C" float *func_00385DD8(int);
extern "C" int func_00385F60(int);
extern "C" float *func_00385CA8(int);

static inline float minimum(float a, float b) { float r; asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float maximum(float a, float b) { float r; asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float abs_s(float x) { float r; asm("abs.s %0,%1" : "=f"(r) : "f"(x)); return r; }

struct St {
    float acc; float *vel; float *pos;
    St(float a, float *v, float *p) : acc(a), vel(v), pos(p) {}
};
static inline void spring(St *s, float target, float k, float d, float dt) {
    s->acc += (target - *s->pos) * k;
    s->acc -= *s->vel * d;
    *s->vel += s->acc * dt;
    *s->pos += *s->vel * dt;
    s->acc = 0.0f;
}

static inline void spring1(St *s, float target, float k, float d, float dt) {
    float *v = s->vel;
    float *p = s->pos;
    s->acc += (target - *p) * k;
    s->acc -= *v * d;
    *v += s->acc * dt;
    *p += *v * dt;
    s->acc = 0.0f;
}

struct Coeff {
    float c[2];
    float &operator[](int i) { return c[i]; }
};
static inline float clampf(float v, const float &lo, const float &hi) { return minimum(maximum(v, lo), hi); }
static inline float maxOf(const float &a, const float &b) { return a < b ? b : a; }
struct Map {
    Coeff k;
    float unused[2];
    float lo, hi;
    Map(float x0, float x1, float y0, float y1) {
        float inv = 1.0f / (x1 - x0);
        k[0] = inv * (y1 - y0);
        k.c[1] = inv * (x1 * y0 - x0 * y1);
        lo = y0;
        hi = y1;
    }
    float at(float x) { return clampf(k[0] * x + k.c[1], lo, hi); }
};

extern "C" void func_00406650(W *w)
{
    const float zero = 0.0f;
    float v[2];
    v[0] = abs_s(func_003857A8(w->a0));
    v[1] = abs_s(func_003857C0(w->a0));
    float xa = maxOf(0x1.921fb4p-1f, 0.0f), xb = maxOf(0x1.921fb4p+0f, 0.0f);
    float x = minimum(v[0], v[1]);
    Map m(xa, zero, zero, xb);
    float r = func_0057D2B8(m.at(x)) * 0x1.41b2f4p-4f;
    St s(zero, func_003865B8(w->a8), func_003865A8(w->a8));
    spring1(&s, r, 100.0f, 20.0f, w->dt);
    *func_00385D48(w->a0) = *func_003865A8(w->a8);
    if (func_00402270((void *)w->a14, (int *)*w->a10) != 3) return;
    St a(zero, func_003865D8(w->a8), func_003865C8(w->a8));
    St b(zero, func_00386518(w->a8), func_00385DB8(w->a0));
    if (*func_00385B48(w->a0) >= 0.1f && *func_00385B48(w->a0) <= 0.9f) {
        spring(&a, 0x1.00e994p+0f, 64.0f, 16.0f, w->dt);
        spring(&b, -0.05f, 64.0f, 16.0f, w->dt);
    } else if (*func_00385DD8(w->a0) >= 0.1f && *func_00385DD8(w->a0) <= 0.9f) {
        float tb = -0.05f;
        float t = func_00385F60(w->aC) == 1 ? 0x1.a876c8p-1f : 0x1.af2a82p-1f;
        spring(&a, t, 64.0f, 16.0f, w->dt);
        spring(&b, tb, 64.0f, 16.0f, w->dt);
    } else {
        spring(&a, 0.0f, 64.0f, 16.0f, w->dt);
        spring(&b, 0.0f, 64.0f, 16.0f, w->dt);
    }
    *func_00385D48(w->a0) += *func_003865C8(w->a8);
    *func_00385CA8(w->a0) = -*func_003865C8(w->a8) * 0.5f;
}
