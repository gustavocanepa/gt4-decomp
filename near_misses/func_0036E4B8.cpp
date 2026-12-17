/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (hand-built wheel addresses (self+0x164); dyn alias mixed with re-reads; w[2] mirror array; second pointer to the same wheel; tq reused; empty cases to force a jump table). Rewritten naturally it is 264 of 266 instructions off. Not part of the build. */
/* Differential update. For each axle pair it computes the slip between wheel A and its pair B (pair 0x7F means
 * "use A") and switches on the axle's differential type: types 3/4 are torque-sensing (with an unlock check that
 * downgrades the type to 1) and type 5 is viscous (clamped by min(diff*diff, preload)); both share the spread()
 * inline, whose two copies cross-jumping merges into the original's shared tail. A second switch then applies
 * open (per-wheel speed integration), locked (axle speed times split) or limited-slip behaviour (bias h, setting
 * the slipping flag for types 3/4). The empty cases force the original's 8-entry jump table. */
typedef unsigned char u8;

struct Gear {
    u8 type;
    u8 hasSplit;            /* 0x01 */
    char pad2;
    u8 mainAxle;            /* 0x03 */
    char pad4[0x10 - 0x4];
    u8 diffType[4];         /* 0x10 */
    float preload[2];       /* 0x14 */
    float accelRate[2];     /* 0x1C */
    float decelRate[2];     /* 0x24 */
    char pad2C[0x90 - 0x2C];
    float split[2];         /* 0x90 */
    char pad98[0xB4 - 0x98];
    float inertia[2];       /* 0xB4 */
};
struct Eng {
    char pad0[0x234];
    Gear gear;
};
struct Wheel {
    char pad0[0x20];
    float speed;            /* 0x20 */
    char pad24[0x78 - 0x24];
    float contact;          /* 0x78 */
    char pad7C[0x84 - 0x7C];
    float torque;           /* 0x84 */
    char pad88[0xEC - 0x88];
};
struct Sub {
    char pad0[0x60];
    Wheel wheel[4];         /* 0x60 */
    char pad410[0x448 - 0x410];
    float dt;               /* 0x448 */
    char pad44C[0x524 - 0x44C];
    u8 slipping[8];         /* 0x524 */
    float axleSpeed[2];     /* 0x52C */
    float axleTorque[2];    /* 0x534 */
};
struct Car {
    char pad0[0x10];
    Eng *eng;               /* 0x10 */
    char pad14[0x104 - 0x14];
    Sub sub;                /* 0x104 */
};
struct Selection {
    u8 b0;
    u8 wheelCount;
    u8 count;               /* 0x02 */
    u8 b3;
    char pad4[0x8 - 0x4];
    u8 wheels[4];           /* 0x08 */
    u8 index[4];            /* 0x0C */
    u8 kind[4];             /* 0x10 */
    u8 wheelKind[16];       /* 0x14 */
    u8 pair[8];             /* 0x24 */
};

extern "C" Selection *func_00359510(Eng *e);

static inline int axleOf(Selection *s, int i) { int r = 0; if (i < s->count) r = s->kind[i]; return r; }
static inline float splitOf(Gear *g, int axle) {
    float r = g->split[axle];
    if (g->hasSplit) r = g->split[g->mainAxle];
    return r;
}

static inline void spread(Wheel *wa, Wheel *wb, float diff, float t) {
    if (0.0f < diff) {
        wa->torque -= t;
        wb->torque += t;
    } else if (diff < 0.0f) {
        wa->torque += t;
        wb->torque -= t;
    }
}

static inline Wheel *wheelAt(Car *self, int i) { return (Wheel *)((char *)self + 0x164) + i; }

extern "C" void func_0036E4B8(Car *self) {
    Sub *dyn = &self->sub;
    Eng *eng = self->eng;
    Gear *gear = &eng->gear;
    Selection *sel = func_00359510(eng);
    float dt = self->sub.dt;
    int i;

    for (i = 0; i < sel->count; i++) {
        int a = sel->index[i];
        int b = sel->pair[a];
        int axle = axleOf(sel, i);
        if (b == 0x7F) b = a;
        Wheel *wa = &self->sub.wheel[a];
        Wheel *wb = &self->sub.wheel[b];
        Wheel *w[2];
        int type = gear->diffType[axle];
        float diff = wa->speed - wb->speed;
        w[0] = wa;
        w[1] = wb;
        float t;
        switch (type) {
        case 0: case 1: case 2: case 6: case 7:
            break;
        case 3: case 4: {
            float tq = dyn->axleTorque[i];
            if (0.0f <= tq) t = tq * gear->accelRate[axle];
            else t = gear->decelRate[axle] * -tq;
            tq = gear->preload[axle];
            if (t < tq) t = tq;
            if (dyn->slipping[i]) {
                float lim = t + t;
                float d = wa->torque - wb->torque;
                if (lim < d || d < -lim) {
                    dyn->slipping[i] = 0;
                } else {
                    type = 1;
                    break;
                }
            }
            spread(wa, wb, diff, t);
            break;
        }
        case 5: {
            float s = diff * diff;
            if (gear->preload[axle] < s) s = gear->preload[axle];
            t = gear->accelRate[axle] * s;
            spread(wa, wb, diff, t);
            break;
        }
        }
        switch (type) {
        case 0:
            for (int j = 0; j < sel->wheels[i]; j++) {
                Wheel *p = w[j];
                int k = j == 0 ? a : b;
                Wheel *q = &self->sub.wheel[k];
                float old = q->speed;
                float nw = old + p->torque * gear->inertia[axle] * dt;
                if (p->contact != 0.0f) {
                    if (0.0f < old) { if (nw < 0.0f) nw = 0.0f; }
                    else if (old < 0.0f) { if (0.0f < nw) nw = 0.0f; }
                    else nw = 0.0f;
                }
                q->speed = nw;
            }
            break;
        case 1: {
            float v = splitOf(gear, axle) * dyn->axleSpeed[i];
            wheelAt(self, a)->speed = wheelAt(self, b)->speed = v;
            break;
        }
        default: {
            float h = diff * 0.5f;
            float e = (w[0]->torque - w[1]->torque) * gear->inertia[axle] * 0.5f * dt;
            h = h + e;
            if (diff * h < 0.0f) {
                if (type == 3 || type == 4) dyn->slipping[i] = 1;
                h = 0.0f;
            }
            float v = splitOf(gear, axle) * dyn->axleSpeed[i];
            wheelAt(self, a)->speed = v + h;
            wheelAt(self, b)->speed = v - h;
            break;
        }
        }
    }
}
