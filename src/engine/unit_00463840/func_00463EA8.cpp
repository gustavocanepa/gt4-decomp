/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Braking check of the AI driver (inferred), called by the driver controller func_00465078.
 * Tracks the course section the car is in (by distance along the lap, with wrap-around at the
 * lap length) and, on a section change, refreshes the line data (func_004679C0). When the car
 * is above the section's target speed it estimates the braking distance from its speed down to
 * the target with the tyre grip of the driven wheels, the section slope and grip percentage,
 * aero drag and a few safety margins, and compares it with the straight distance to the
 * section's point: brake = 1 when braking should start soon, 2 when it is late (and the phase
 * moves to 3/4). Returns a throttle factor (1 = none) scaled by the brake balance.
 * Field meanings are inferred from use.
 */
typedef float f32;

struct WheelSlot { char pad0[0x20]; f32 load; char pad24[0xEC - 0x24]; };
struct CarState {
    f32 x, y;
    char pad8[0x90 - 0x8];
    WheelSlot wheels[4];
    char pad440[0x464 - 0x440];
    union {
        int control;
        struct { short pad; signed char kind; unsigned char mode; };
    };
    char pad468[0x4A4 - 0x468];
    f32 distance;
    char pad4A8[0x4B1 - 0x4A8];
    unsigned char flags;
    char pad4B2[0x4E8 - 0x4B2];
    f32 brakeFront, brakeRear;
    char pad4F0[0x53C - 0x4F0];
    f32 speed;
};
struct Spec {
    char pad0[0x2D0];
    f32 radius[4];
    char pad2E0[0xFF0 - 0x2E0];
    f32 load[4];
};
struct Body {
    char pad0[0x4];
    Spec spec;
    char pad1004[0x101C - 0x1004];
    f32 minBrake;
    char pad1020[0x103C - 0x1020];
    f32 wheelbase;
};
struct Car {
    char pad0[0x10];
    Body *body;
    char pad14[0x104 - 0x14];
    CarState state;
};
struct Axles {
    unsigned char pad0;
    unsigned char count;
    char pad2[0xC - 0x2];
    unsigned char front;
    char padD[0x10 - 0xD];
    unsigned char rear;
    char pad11[0x3C - 0x11];
    signed char driven[4];
};
struct Grip { f32 value; char pad4[0x4]; f32 share[2]; char pad10[0x16C - 0x10]; f32 scale; char pad170[0x1AC - 0x170]; char curve[0xC]; };
struct Record {
    char pad0;
    signed char grip;
    signed char bias;
    char pad3;
    f32 x, y;
    char padC[0x12 - 0xC];
    signed char kind;
    char pad13[0x14 - 0x13];
    f32 start;
    char pad18[0x1C - 0x18];
    f32 slope;
    char pad20[0x28 - 0x20];
    unsigned char flat;
};
struct View {
    unsigned char mode, stride;
    short unknown;
    int count;
    void *data;
    View(void *, int) __asm__("func_00469F08");
};
struct VEntry { short delta, index; int (*fn)(void *); };
struct Race { char pad0[0x10140]; char *vtable; };
struct Rival { char pad0[0x58]; f32 speed; };
struct Params { f32 base; char pad4[0x6C - 0x4]; f32 bias; f32 a; f32 c; };
struct Driver {
    char pad0[0x18];
    short timer;
    char pad1A[0x1C - 0x1A];
    unsigned char line;
    unsigned char section;
    unsigned char phase;
    unsigned char braking;
    char pad20[0x24 - 0x20];
    f32 cruise;
    f32 target;
    char pad2C[0x43 - 0x2C];
    signed char brake;
    f32 boost;
    char pad48[0x51 - 0x48];
    signed char rival;
    char pad52[0x6A - 0x52];
    unsigned char margin;
    char pad6B[0x70 - 0x6B];
    f32 gain;
    char pad74[0xBC - 0x74];
    f32 scale;
    char padC0[0xE4 - 0xC0];
    Race *race;
    Car *car;
    void *course;
};
struct Tuning { char pad0[0xB]; unsigned char scaled; char padC[0xDC - 0xC]; char curveA[0xC]; char curveB[0xC]; };

extern "C" Tuning D_00623E50;
extern "C" f32 func_0046A0B0(void *);
extern "C" Record *func_00469FC8(View *, int);
extern "C" int func_003F33D8(Car *);
extern "C" void func_004684A8(Car *, int, f32);
extern "C" void func_004679C0(Driver *) throw();
extern "C" Params *func_00463BB8(Driver *) throw();
extern "C" f32 func_00359568(void *, f32);
extern "C" f32 func_00463988(Driver *, f32, f32) throw();
extern "C" Axles *func_00359510(Body *);
extern "C" Grip *func_00360F80(Body *, int, int);
extern "C" f32 func_00467470(Car *, int) throw();
extern "C" f32 func_0057D2B8(f32);
extern "C" Rival *func_0034C190(Race *, int);
extern "C" f32 func_00469490(Driver *) throw();

static inline bool isDriven(Axles *a, int i) { if (i >= a->count) return false; return a->driven[i] > 0; }
static inline f32 root(f32 x) { f32 r; __asm__ volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" f32 func_00463EA8(Driver *self) {
    f32 result = 1.0f;
    Car *car = self->car;
    Body *body = car->body;
    CarState *s = &car->state;
    void *course = self->course;
    self->brake = 0;
    if (self->line == 4)
        return result;
    View view(course, self->line);
    int changed = 0;
    int n = view.count;
    f32 length = func_0046A0B0(course);
    if (self->section == 0 && length * 0.5f < s->distance) {
        self->section = n;
        changed = 1;
    } else if (self->section < n && func_00469FC8(&view, self->section)->start <= s->distance) {
        changed = 1;
        self->section++;
    } else if (self->section == n && s->distance < length * 0.5f) {
        self->section = 0; /* wrapped to the start: not a section change */
        changed = 0;
    } else if (self->section != 0 && s->distance < func_00469FC8(&view, self->section - 1)->start) {
        changed = 1;
        self->section--;
    }
    if (changed) {
        if (func_003F33D8(self->car) && (self->phase == 1 || self->phase == 2) &&
            self->cruise - 0x1.0aaaa8p+3f < s->speed) /* 8.333332 */
            func_004684A8(self->car, 0, self->cruise);
        func_004679C0(self);
    }
    Params *p = func_00463BB8(self);
    int cur = self->section;
    unsigned char braking = self->braking;
    f32 target = self->target;
    if (cur == n)
        cur = 0;
    if (func_00469FC8(&view, cur)->bias == -128) {
        cur++;
        if (cur >= n)
            cur -= n;
    }
    if (self->phase == 3 || self->phase == 4) {
        self->brake = 2;
    } else if (braking && target < s->speed) {
        f32 base = p->base;
        f32 scale = self->scale;
        int mode = (unsigned char)s->kind;
        if (s->kind == 0)
            scale = 1.0f;
        if (D_00623E50.scaled && (unsigned)(mode - 1) < 2 && !s->mode) {
            f32 x = func_00359568(D_00623E50.curveA, scale);
            scale += func_00463988(self, x, func_00359568(D_00623E50.curveB, scale));
        }
        base *= scale;
        if ((s->control & 0xFFFF0000) == 0x10000)
            base *= self->gain;
        Spec *spec = &body->spec;
        Axles *axles = func_00359510(body);
        int front = axles->front;
        int rear = axles->rear;
        int kind = func_00469FC8(&view, cur)->kind;
        Grip *g = func_00360F80(body, front, kind);
        f32 share = g->share[kind];
        share *= func_00467470(self->car, kind);
        share *= func_00359568(g->curve, body->wheelbase * 0.5f / spec->radius[rear]);
        share *= g->scale;
        f32 grip = share * spec->load[rear];
        if (!(s->flags & 0x10)) {
            f32 sum = 0.0f;
            int used = 0;
            for (int i = 0; i < axles->count; i++) {
                if (isDriven(axles, i)) {
                    used++;
                    WheelSlot *w = &self->car->state.wheels[i];
                    sum += w->load;
                }
            }
            if (used)
                grip = grip * sum / used;
        }
        f32 speed = s->speed;
        f32 dist = 0.0f;
        int steps = 1;
        f32 v2 = speed;
        for (int i = 1; i <= steps; i++) {
            f32 v1 = v2;
            if (i == steps)
                v2 = target;
            else
                v2 = speed + (target - speed) * i / (f32)steps;
            f32 a = p->a;
            f32 d1 = a * v1 * v1 + 1.0f;
            f32 d2 = a * v2 * v2 + 1.0f;
            f32 c = p->c;
            if (func_00469FC8(&view, cur)->flat == 1)
                c = 0.0f;
            d1 += c;
            d2 += c;
            /* v^2 / 2a with a = g * grip * mean drag term (g written as 9.799999) */
            f32 inv = body->minBrake;
            f32 lim = 1.0f / (2.0f * (grip * 0x1.399998p+3f * (d1 + d2) * 0.5f));
            if (inv < lim)
                inv = lim;
            inv *= 1.0f - func_0057D2B8(func_00469FC8(&view, cur)->slope);
            dist += (v1 + v2) * (v1 - v2) * inv;
        }
        if (!(s->kind == 1 || s->kind == 2) && !s->mode)
            dist += s->speed;
        f32 factor = func_00469FC8(&view, cur)->grip;
        factor = factor * 0x1.47ae14p-7f + 1.0f; /* percent: 0.01 */
        if (factor < 0x1.999998p-4f)             /* 0.1 */
            factor = 0x1.999998p-4f;
        dist *= factor;
        if (1.0f < base)
            dist /= base;
        Race *race = self->race;
        VEntry *e = (VEntry *)(race->vtable + 0x30);
        if (e->fn((char *)race + e->delta) == 0 && (s->kind == 1 || s->kind == 2)) {
            dist += self->margin;
            if (self->timer == 0 && 0.0f < self->boost) {
                dist += 10.0f;
                if (self->rival != -1 && 0.0f < func_0034C190(self->race, self->rival)->speed)
                    dist += 8.0f;
            }
        }
        f32 dx = func_00469FC8(&view, cur)->x - s->x;
        f32 dy = func_00469FC8(&view, cur)->y - s->y;
        f32 d = root(dx * dx + dy * dy);
        if (dist < d) {
            f32 extra = 0.0f;
            if (base < 1.0f)
                extra = dist * (1.0f / base - 1.0f);
            f32 rem = d - dist;
            if (rem < extra + func_00469490(self))
                self->brake = 1;
            if (0.0f < extra && rem < extra)
                result = rem / extra;
        } else {
            if (!self->phase)
                self->phase = 3;
            else
                self->phase = 4;
            self->brake = 2;
            if (func_003F33D8(self->car))
                func_004684A8(self->car, 1, s->speed);
        }
    }
    if (self->line != 3) {
        f32 m = p->bias;
        if (m < 1.0f) {
            f32 front = s->brakeFront;
            f32 rear = s->brakeRear;
            f32 sum = front + rear;
            if (sum != 0.0f)
                m = (m * front + rear) / sum;
        }
        result *= m;
    }
    return result;
}
