/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 3 of 294 instructions differ. Not part of the build.
 * Scoped preload/slip limits. The open-differential loop picks the wheel index for its speed, as the original does. */
/* Differential update. For each driven axle it takes the speed difference between wheel A and its pair B (pair 0x7F
 * means "use A") and first moves torque between the two wheels: types 3/4 are torque-sensing, with a transfer of at
 * least the preload, and stay locked until the torque difference exceeds twice that transfer; type 5 is viscous, with
 * a transfer that grows with the squared slip up to the preload. It then sets the wheel speeds: open wheels integrate
 * their own torque (a wheel in contact does not reverse), a locked axle turns both at the axle speed, and the other
 * types keep half the slip either side of it, closing the axle once the slip changes sign. */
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

    void integrate(float dv, float grip) {
        float old = speed;
        float nw = old + dv;
        if (grip != 0.0f) {
            if (0.0f < old) { if (nw < 0.0f) nw = 0.0f; }
            else if (old < 0.0f) { if (0.0f < nw) nw = 0.0f; }
            else nw = 0.0f;
        }
        speed = nw;
    }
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

    float timeStep() const { return sub.dt; }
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

enum DiffType {
    DIFF_OPEN = 0,
    DIFF_LOCKED = 1,
    DIFF_TYPE2 = 2,
    DIFF_TORQUE_A = 3,
    DIFF_TORQUE_B = 4,
    DIFF_VISCOUS = 5,
    DIFF_TYPE6 = 6,
    DIFF_TYPE7 = 7
};

extern "C" Selection *func_00359510(Eng *e);

static inline int axleOf(Selection *s, int i) { int r = 0; if (i < s->count) r = s->kind[i]; return r; }
static inline float splitOf(Gear *g, int axle) {
    float r = g->split[axle];
    if (g->hasSplit) r = g->split[g->mainAxle];
    return r;
}

/* Wheel by index (as in func_0036D818). */
static inline Wheel *wheelAt(Car *self, int i) { return self->sub.wheel + i; }

static inline void spread(Wheel *wa, Wheel *wb, float diff, float t) {
    if (0.0f < diff) {
        wa->torque -= t;
        wb->torque += t;
    } else if (diff < 0.0f) {
        wa->torque += t;
        wb->torque -= t;
    }
}

/* Torque difference between the two wheels of an axle. */
static inline float torqueDiff(Wheel **w) { return w[0]->torque - w[1]->torque; }

extern "C" void func_0036E4B8(Car *self) {
    Sub *dyn = &self->sub;
    Eng *eng = self->eng;
    Gear *gear = &eng->gear;
    Selection *sel = func_00359510(eng);
    float dt = self->timeStep();
    int i;

    for (i = 0; i < sel->count; i++) {
        int a = sel->index[i];
        int b = sel->pair[a];
        int axle = axleOf(sel, i);
        if (b == 0x7F) b = a;
        Wheel *wa = wheelAt(self, a);
        Wheel *wb = wheelAt(self, b);
        int type = gear->diffType[axle];
        float diff = wa->speed - wb->speed;
        Wheel *w[2] = { wa, wb };
        float t;
        switch (type) {
        case DIFF_OPEN:
        case DIFF_LOCKED:
        case DIFF_TYPE2:
        case DIFF_TYPE6:
        case DIFF_TYPE7:
            break;
        case DIFF_TORQUE_A:
        case DIFF_TORQUE_B: {
            float tq = dyn->axleTorque[i];
            if (0.0f <= tq) t = tq * gear->accelRate[axle];
            else t = gear->decelRate[axle] * -tq;
            float limit = gear->preload[axle];
            if (t < limit) t = limit;
            if (dyn->slipping[i]) {
                float lim = t + t;
                float d = wa->torque - wb->torque;
                if (lim < d || d < -lim) {
                    dyn->slipping[i] = 0;
                } else {
                    type = DIFF_LOCKED;
                    break;
                }
            }
            spread(wa, wb, diff, t);
            break;
        }
        case DIFF_VISCOUS: {
            float limit = diff * diff;
            if (gear->preload[axle] < limit) limit = gear->preload[axle];
            t = gear->accelRate[axle] * limit;
            spread(wa, wb, diff, t);
            break;
        }
        }
        switch (type) {
        case DIFF_OPEN:
            for (int j = 0; j < sel->wheels[i]; j++) {
                int n = j == 0 ? a : b;
                wheelAt(self, n)->integrate(w[j]->torque * gear->inertia[axle] * dt, w[j]->contact);
            }
            break;
        case DIFF_LOCKED: {
            float v = splitOf(gear, axle) * dyn->axleSpeed[i];
            wheelAt(self, a)->speed = wheelAt(self, b)->speed = v;
            break;
        }
        default: {
            float h = diff * 0.5f;
            h += torqueDiff(w) * gear->inertia[axle] * 0.5f * dt;
            if (diff * h < 0.0f) {
                if (type == DIFF_TORQUE_A || type == DIFF_TORQUE_B) dyn->slipping[i] = 1;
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
