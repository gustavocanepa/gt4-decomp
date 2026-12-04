/* Drivetrain update for one frame (inferred from its fields and callees): sets the drive flags on the
 * driven wheels for the drive layout (gear->type), works out the engine torque (from the engine model, a
 * fixed torque in mode 3, or func_00368628 when func_00368398 says so) and advances the engine rpm, scales
 * it by the gear ratio, sums the wheel reaction torques per axle and applies the torque split. For the
 * limited-slip types (4, 5, 6, 8, 9) it computes a slip limit and decides whether the centre lock holds.
 * Then it integrates the axle speeds: both axles together when locked (state 3), a mean speed plus a
 * damped spread for the viscous types (state 2), or each driven axle on its own, zeroing a speed that
 * changes sign or starts from rest while a wheel of that axle has contact (f78). When the axle speeds
 * cross during a slipping update, the differential locks again.
 * Field names past the documented ones are offsets; UNLIMITED is the 97999.9921875 "no limit" sentinel
 * also used by func_0036D548. */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;

struct Gear {               /* at Eng + 0x234 */
    u8 type;
    u8 hasSplit;            /* 0x01 */
    char pad2;
    u8 mainAxle;            /* 0x03 */
    float lockRate;         /* 0x04 */
    float slipTorque;       /* 0x08 */
    float idleTorque;       /* 0x0C */
    u8 axleDriven[2];       /* 0x10 */
    char pad12;
    u8 engineType;          /* 0x13 */
    char pad14[0x40 - 0x14];
    float ratio[20];        /* 0x40 */
    float splitFrom[2];     /* 0x90 */
    float splitTo[2];       /* 0x98 */
    char padA0[0xB0 - 0xA0];
    float fixedTorque;      /* 0xB0 */
    char padB4[0xBC - 0xB4];
    float inertia[2];       /* 0xBC */
    float diffRate;         /* 0xC4 */
    float fC8;              /* 0xC8 */
};
struct Eng {
    char pad0[0x234];
    Gear gear;              /* 0x234 */
};
struct Wheel {
    char pad0[0x46];
    u8 flags;               /* 0x46 */
    char pad47[0x78 - 0x47];
    float f78;              /* 0x78 */
    char pad7C[0x84 - 0x7C];
    float torque;           /* 0x84 */
    char pad88[0xEC - 0x88];
};
struct Sub {                /* at Car + 0x104 */
    char pad0[0x60];
    Wheel wheel[4];         /* 0x60 */
    char pad410[0x448 - 0x410];
    float dt;               /* 0x448 */
    char pad44C[0x468 - 0x44C];
    float f468;
    char pad46C[0x490 - 0x46C];
    float f490;
    float f494;
    char pad498[0x4E8 - 0x498];
    float f4E8;
    char pad4EC[0x4FA - 0x4EC];
    s16 s4FA;
    float rpm;              /* 0x4FC */
    char pad500[0x50C - 0x500];
    float f50C;
    float f510;
    char pad514[0x518 - 0x514];
    float f518;
    float absTorque;        /* 0x51C */
    union {
        unsigned int word;  /* 0x520 */
        struct {
            u8 gearNo;      /* 0x520 */
            char pad521;
            u8 mode;        /* 0x522 */
            u8 locked;      /* 0x523 */
        } b;
    } u;
    char pad524[0x52C - 0x524];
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
    u8 wheelCount;          /* 0x01 */
    u8 count;               /* 0x02 */
    u8 b3;
    char pad4[0xC - 0x4];
    u8 index[4];            /* 0x0C */
    u8 kind[4];             /* 0x10 */
    u8 wheelKind[16];       /* 0x14 */
    u8 pair[8];             /* 0x24 */
    u8 wheelAxle[16];       /* 0x2C */
    s8 side[8];             /* 0x3C */
};

#define UNLIMITED 97999.9921875f

extern "C" void func_00354CE8(Car *self);
extern "C" float func_003554A0(Car *self, float x);
extern "C" float func_003560F0(Car *self);
extern "C" float func_00356BB8(Car *self);
extern "C" float func_00356E58(float x, s16 a);
extern "C" Selection *func_00359510(Eng *e);
extern "C" int func_00368398(Gear *g);
extern "C" float func_00368628(Car *self);
extern "C" float func_0036D548(Car *self, float x, float y, float z);
extern "C" float func_0036D738(float x) __attribute__((const));
extern "C" int func_0036D7A8(Car *self) throw();
extern "C" int func_003F1F88(Gear *g);
extern "C" int func_003F1F98(Gear *g);
extern "C" float func_003F2110(Car *self);

static inline bool splitsTorque(Gear *g) { return g->hasSplit != 0; }
static inline int isFront(Selection *s, int i) { if (i >= s->wheelCount) return 0; return s->side[i] > 0; }
static inline int isRear(Selection *s, int i) { if (i >= s->wheelCount) return 0; return s->side[i] < 0; }

static inline Wheel *wheelAt(Car *self, int i) { return self->sub.wheel + i; }

extern "C" void func_0036D818(Car *self) {
    Sub *dyn = &self->sub;
    float torque = 0.0f;
    Eng *eng = self->eng;
    Gear *gear = &eng->gear;
    Selection *layout = func_00359510(eng);
    float dt = self->sub.dt;

    if (dyn->u.b.mode != 0) {
        for (int i = 0; i < layout->wheelCount; i++) {
            Wheel *wheel = self->sub.wheel + i;
            int front = isFront(layout, i);
            int rear = isRear(layout, i);
            switch (gear->type) {
            case 0: case 4: case 5: case 6:
                if (rear) wheel->flags |= 8;
                break;
            case 1: case 9:
                if (front) wheel->flags |= 8;
                break;
            case 2:
                if (front) wheel->flags |= 8;
                if (rear) wheel->flags |= 4;
                break;
            case 3: case 7: case 8: case 10:
                if (front) wheel->flags |= 4;
                if (rear) wheel->flags |= 8;
                break;
            }
        }
    }

    if (func_00368398(gear)) {
        torque = func_00368628(self);
        if (dyn->u.b.mode == 0) torque = 0.0f;
    } else if (dyn->u.b.mode != 0) {
        float engineTorque;
        if (func_003F1F98(gear)) {
            engineTorque = func_003F2110(self);
        } else if (gear->type == 7) {
            engineTorque = func_003554A0(self, func_003560F0(self));
            engineTorque += func_00356BB8(self);
        } else if (gear->engineType == 4) {
            float x = dyn->f494;
            engineTorque = func_003554A0(self, x);
            engineTorque += func_00356E58(x, dyn->s4FA);
        } else {
            engineTorque = func_003554A0(self, dyn->f494);
        }
        torque = engineTorque;
        if (dyn->u.b.mode != 1) {
            if (dyn->u.b.mode == 3) {
                torque = gear->fixedTorque;
            } else {
                torque = dyn->f4E8 * 0.05f;
                if (engineTorque > 0.0f) torque += func_0036D738(dyn->f50C - dyn->f510) * engineTorque;
            }
            if (dyn->f50C < dyn->f510) torque = -torque;
            dyn->rpm += (engineTorque - torque) * gear->fC8 * dt;
        }
    }
    func_00354CE8(self);
    if (gear->type != 7) dyn->absTorque = torque >= 0.0f ? torque : -torque;

    int gearIndex = dyn->u.b.gearNo;
    if (func_003F1F88(gear)) {
        if (gearIndex >= 2) gearIndex = 1;
    }
    float slip = 0.0f;
    torque *= gear->ratio[gearIndex];
    float axleLoad[4];
    float inertia[4];
    int i;
    for (i = 0; i < layout->count; i++) axleLoad[i] = 0.0f;
    for (i = 0; i < layout->wheelCount; i++) axleLoad[layout->wheelKind[i]] += self->sub.wheel[i].torque;
    if (splitsTorque(gear)) {
        int main = gear->mainAxle;
        axleLoad[1 - main] *= gear->splitFrom[1 - main] * gear->splitTo[main];
    }
    int state = 0;

    switch (gear->type) {
    case 0: case 1: case 7:
        break;
    case 2:
        state = 1;
        break;
    case 3: case 10:
        state = 2;
        break;
    case 4: case 5: case 6: case 8: case 9: {
        slip = 0.0f;
        float limit = slip;
        switch (gear->type) {
        case 4:
            if (gear->lockRate == 1.0f) limit = UNLIMITED;
            else if (!(dyn->f490 > 0.2f)) {
                limit = UNLIMITED;
                if (!(torque <= 0.0f) && (dyn->u.word & 0x00FF00FF) != 0x10000) limit = gear->lockRate * torque;
            }
            break;
        case 5:
            limit = func_0036D548(self, torque, axleLoad[0], axleLoad[1]);
            if (limit != UNLIMITED && limit != -UNLIMITED) limit = limit * torque * 0.5f;
            break;
        case 6:
            if (!(dyn->f490 > 0.2f)) {
                limit = UNLIMITED;
                if ((dyn->u.word & 0x00FF00FF) != 0x10000) {
                    float x = dyn->f468;
                    if (x < 0.0f) x = -x;
                    x = 1.0f - x * gear->lockRate;
                    if (x < 0.0f) x = 0.0f;
                    if (x < 0.99f) limit = x;
                }
            }
            if (limit != UNLIMITED && limit != -UNLIMITED) limit = limit * torque * 0.5f;
            break;
        case 8: case 9:
            limit = gear->lockRate * torque;
            break;
        }
        u8 locked = dyn->u.b.locked;
        if (locked) {
            if (limit == UNLIMITED) state = 3;
            else if (limit == -UNLIMITED) { dyn->u.b.locked = 0; locked = 0; }
            else {
                int main = gear->mainAxle;
                float diff = axleLoad[1 - main] - axleLoad[main] - torque;
                if (diff < 0.0f) diff = -diff;
                float range = limit;
                if (limit < 0.0f) range = -limit;
                if (range < diff) { dyn->u.b.locked = 0; locked = 0; }
                else state = 3;
            }
        }
        if (!locked) {
            if (limit == -UNLIMITED) slip = 0.0f;
            else {
                if (limit != UNLIMITED) {
                    slip = limit;
                    if (slip < 0.0f) slip = -slip;
                } else {
                    slip = gear->slipTorque;
                }
            }
            if (slip != 0.0f) state = 1;
        }
        if (state != 0) {
            for (int i = 0; i < layout->wheelCount; i++) {
                if (layout->wheelAxle[i] != gear->mainAxle) wheelAt(self, i)->flags |= 4;
            }
        }
        break;
    }
    }

    float idle = 0.0f;
    if (!func_00368398(gear)) {
        u8 mode = dyn->u.b.mode;
        if (mode == 1) {
            int g = dyn->u.b.gearNo;
            if (func_003F1F88(gear)) {
                if (g >= 2) g = 1;
            }
            idle = gear->idleTorque * gear->ratio[g];
            if (dyn->u.b.gearNo == 0) idle = -idle;
            if (func_003F1F98(gear)) idle *= dyn->f518;
        }
    }

    if (state == 3) {
        float before = dyn->axleSpeed[0];
        dyn->axleSpeed[0] = before + (torque + axleLoad[0] + axleLoad[1]) / (gear->inertia[0] + gear->inertia[1] + idle) * dt;
        if (func_0036D7A8(self) && (dyn->axleSpeed[0] * before < 0.0f || before == 0.0f)) dyn->axleSpeed[0] = 0.0f;
        dyn->axleSpeed[1] = dyn->axleSpeed[0];
        float half = torque * 0.5f;
        dyn->axleTorque[0] = half;
        dyn->axleTorque[1] = half;
    } else if (state == 2) {
        float speed = (dyn->axleSpeed[0] + dyn->axleSpeed[1]) * 0.5f;
        float before = speed;
        speed += (torque + axleLoad[0] + axleLoad[1]) / (gear->inertia[0] + gear->inertia[1] + idle) * dt;
        if (func_0036D7A8(self) && (speed * before < 0.0f || before == 0.0f)) speed = 0.0f;
        float spread = dyn->axleSpeed[0] - dyn->axleSpeed[1];
        float lockTorque = gear->lockRate * spread;
        float correction = ((axleLoad[0] - axleLoad[1]) - lockTorque) * gear->diffRate * dt;
        spread *= 0.5f;
        float spreadBefore = spread;
        spread += correction;
        if (spreadBefore * spread < 0.0f) spread = 0.0f;
        float half = torque * 0.5f;
        dyn->axleTorque[0] = half;
        dyn->axleSpeed[0] = speed + spread;
        dyn->axleSpeed[1] = speed - spread;
        dyn->axleTorque[1] = half;
    } else {
        float gapBefore = 0.0f;
        float axleValue;    /* reused: the speed step in the loop, the carried speed on lock */
        switch (gear->type) {
        case 1:
            inertia[0] = gear->inertia[0] + idle;
            inertia[1] = 0.0f;
            dyn->axleTorque[0] = torque;
            dyn->axleTorque[1] = 0.0f;
            break;
        case 2: {
            inertia[0] = gear->inertia[0] + idle;
            inertia[1] = gear->inertia[1];
            float split = gear->lockRate * (dyn->axleSpeed[0] - dyn->axleSpeed[1]);
            dyn->axleTorque[1] = split;
            dyn->axleTorque[0] = torque - split;
            break;
        }
        case 0: case 7:
            inertia[0] = 0.0f;
            inertia[1] = gear->inertia[1] + idle;
            dyn->axleTorque[0] = 0.0f;
            dyn->axleTorque[1] = torque;
            break;
        case 4: case 5: case 6: case 8:
            inertia[0] = gear->inertia[0];
            inertia[1] = gear->inertia[1] + idle;
            if (dyn->axleSpeed[0] > dyn->axleSpeed[1]) {
                dyn->axleTorque[1] = torque + slip;
                dyn->axleTorque[0] = -slip;
            } else {
                dyn->axleTorque[0] = slip;
                dyn->axleTorque[1] = torque - slip;
            }
            break;
        case 9:
            inertia[0] = gear->inertia[0] + idle;
            inertia[1] = gear->inertia[1];
            if (dyn->axleSpeed[0] > dyn->axleSpeed[1]) {
                dyn->axleTorque[1] = slip;
                dyn->axleTorque[0] = torque - slip;
            } else {
                dyn->axleTorque[0] = torque + slip;
                dyn->axleTorque[1] = -slip;
            }
            break;
        }
        if (state == 1) gapBefore = dyn->axleSpeed[0] - dyn->axleSpeed[1];
        for (int i = 0; i < layout->count; i++) {
            int wheelIndex = layout->index[i];
            int axle = 0;
            if (i < layout->count) axle = layout->kind[i];
            if (gear->axleDriven[axle]) {
                axleValue = 0.0f;
                float before = dyn->axleSpeed[axle];
                if (inertia[axle] != 0.0f) axleValue = (dyn->axleTorque[axle] + axleLoad[axle]) / inertia[axle] * dt;
                float speed = before + axleValue;
                dyn->axleSpeed[axle] = speed;
                int pair = layout->pair[wheelIndex];
                if (pair == 0x7F) pair = wheelIndex;
                if ((wheelAt(self, wheelIndex)->f78 != 0.0f || wheelAt(self, pair)->f78 != 0.0f) &&
                    (speed * before < 0.0f || before == 0.0f))
                    dyn->axleSpeed[axle] = 0.0f;
            }
        }
        if (state == 1) {
            float gapAfter = dyn->axleSpeed[0] - dyn->axleSpeed[1];
            if ((gapBefore > 0.0f && gapAfter <= 0.0f) || (gapBefore < 0.0f && gapAfter >= 0.0f)) {
                int main = gear->mainAxle;
                axleValue = dyn->axleSpeed[main];
                dyn->axleSpeed[1 - main] = axleValue;
                if (gear->type == 4 || gear->type == 5 || gear->type == 6 || gear->type == 9) dyn->u.b.locked = 1;
            }
        }
    }
}
