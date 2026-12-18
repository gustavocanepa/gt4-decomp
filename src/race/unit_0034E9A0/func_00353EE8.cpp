/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

/* func_00353EE8: computes the force-feedback level of a car's steering wheel and writes it to the
 * car's actuator packet (inferred from the code: AutomobileDeviceConfig's FFB level and FFB assist
 * settings, the tyre loads and slips, the steering angle and the steering-input delta).
 *  - The packet's effect bytes are cleared and the device configuration is filled in by the car's
 *    controller (vtable slot 4).
 *  - While the car is stopped or held (state 1 or 2, or the hold flag) only a centring level from the
 *    steering input is sent.
 *  - Otherwise the force is the sum of the driven wheels' loads (each scaled by a grip factor from
 *    slip and lateral force), divided by the car's weight and shaped by a response curve; then the
 *    FFB level scale, the optional assist (wheel speed response and damping), the steering-input
 *    rate and the steering angle are added, plus the self-aligning torque of the driven wheels.
 *  - At low speed without assist the force only centres the steering; on a force-feedback wheel
 *    (device type 3) the tone bytes are copied and the assist gain reduces the force while it pulls
 *    the same way the steering input moves.
 *  - A fade-in counter ramps the force up after a reset; the result is sent centred on 0x80. */

/* Tone bytes copied to the packet on a force-feedback wheel. */
struct FfbTone {
    f32 unk70, unk74;
    u8 unk78;
    u8 effect0, effect1, effect2;   /* 0x79: copied to Packet::effect */
    u8 limitMode;               /* 0x7C: 0 scale after gain, 1 clamp to gain, 2 clamp to level */
    u8 pad7D[3];
};

/* One force-feedback tuning record (0xB0 bytes): pad, wheel, wheel with the alternative curve. */
struct FfbParams {
    f32 aligningGain;           /* 0x00 */
    f32 gain;                   /* 0x04 */
    f32 altGain;                /* 0x08 */
    f32 curve[4];               /* 0x0C: response curve */
    f32 altCurve[4];            /* 0x1C */
    f32 inputRateGain;          /* 0x2C */
    f32 steerGain;              /* 0x30 */
    f32 steerLimit;             /* 0x34 */
    f32 assistGain;             /* 0x38 */
    f32 assistDamping;          /* 0x3C */
    f32 assistCurve[4];         /* 0x40 */
    u8 gripEnabled;             /* 0x50 */
    u8 pad51[3];
    f32 gripBase;               /* 0x54 */
    f32 gripSlipGain;           /* 0x58 */
    f32 gripSlipScale;          /* 0x5C */
    f32 gripLateralGain;        /* 0x60 */
    f32 unk64, unk68, unk6C;
    FfbTone tone;               /* 0x70 */
    f32 levelScale[3];          /* 0x80: indexed by the FFB level setting */
    f32 unk8C, unk90, unk94, unk98, unk9C, unkA0;
    char assistTable[12];       /* 0xA4: steering-input delta -> assist gain */
};
extern FfbParams D_008436B0[3];
extern u8 D_00622173;           /* assist mode: 0 off, 1 at low speed, 2 always */

struct Packet {
    char pad0[2];
    u8 level;                   /* 0x02: force, 0x80 = centre */
    char pad3[5];
    short unk8;
    u8 unkA, unkB;
    char padC;
    u8 effect[3];               /* 0x0D */
};
struct AutomobileDeviceConfig { char pad[0x10]; };
struct VtableEntry { short delta; short index; void *fn; };
struct Controller { char pad[0xD0]; VtableEntry *vt; };
struct Driver { char pad[0x64]; VtableEntry *vt; };
struct Player { char pad[0x84]; Driver *driver; };
struct CarSpec {
    char pad[0x31C];
    f32 caster;                 /* 0x31C */
    char pad320[0x1040 - 0x320];
    f32 weight;                 /* 0x1040 */
    char pad1044[0x10D3 - 0x1044];
    u8 isWheelDevice;           /* 0x10D3 */
};
struct WheelLayout {
    u8 unk0, count;
    char pad2[0x2C - 2];
    u8 id[0x10];                /* 0x2C */
    s8 driven[0x10];            /* 0x3C */
};
struct Wheel {                  /* 0xEC bytes */
    f32 steerAngle;             /* 0x00 */
    char pad4[0x18 - 4];
    f32 spin;                   /* 0x18 */
    f32 angularSpeed;           /* 0x1C */
    char pad20[0x34 - 0x20];
    f32 slip;                   /* 0x34 */
    char pad38[0x48 - 0x38];
    f32 aligningTorque;         /* 0x48 */
    char pad4C[0x68 - 0x4C];
    f32 load;                   /* 0x68 */
    char pad6C[0x70 - 0x6C];
    f32 lateralForce[2];        /* 0x70 */
    char pad78[0xEC - 0x78];
};
struct Vec3 { f32 v[3]; };
struct Mat44 { f32 m[4][4]; };
struct Steering {               /* at car + 0x104 */
    char pad0[8];
    Mat44 frame;                /* 0x08 */
    char pad48[0x454 - 0x48];
    short input;                /* 0x454 */
    short prevInput;            /* 0x456 */
    char pad458[0x45A - 0x458];
    short inputTarget;          /* 0x45A */
    char pad45C[0x465 - 0x45C];
    u8 deviceType;              /* 0x465: 3 = force-feedback wheel */
    u8 state;                   /* 0x466 */
    u8 hold;                    /* 0x467 */
    f32 angle;                  /* 0x468 */
    char pad46C[0x544 - 0x46C];
    f32 velocityX, velocityZ;   /* 0x544 */
    char pad54C[0x633 - 0x54C];
    u8 fadeIn;                  /* 0x633 */
};
struct Car {
    Player *player;
    void *course;
    char pad8[0xC - 8];
    Controller *controller;
    CarSpec *spec;
    char pad14[0x104 - 0x14];
    Steering steering;          /* 0x104 */
};

extern "C" {
WheelLayout *func_00359510(CarSpec *);
Packet *func_00353EB8(Car *);
void AutomobileDeviceConfig__setDefault(AutomobileDeviceConfig *);
s32 race__readS16At0x0(AutomobileDeviceConfig *);    /* FFB level */
s32 race__readS16At0x2(AutomobileDeviceConfig *);    /* FFB assist */
s32 func_0034C998(void *);
f32 func_0035A9D0(void *curve, f32 *derivative, f32 x);
s32 race__readWordFromGlobal0x845BF0(void);
f32 func_003F7C90(s32);
f32 func_00359568(void *table, f32 x);
f32 func_0057D1F0(f32);         /* sin */
f32 func_0057D2B8(f32);         /* cos */
}

static inline f32 sqrtf_(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

#define WHEEL(car, i) ((Wheel *)((char *)(car) + 0x164) + (i))

static inline int isDriven(WheelLayout *layout, s32 i) { return i < layout->count && layout->driven[i] > 0; }

extern "C" void func_00353EE8(Car *car) {
    s32 mode = 0;
    Steering *st = &car->steering;
    CarSpec *spec = car->spec;
    WheelLayout *layout = func_00359510(car->spec);
    Packet *pkt = func_00353EB8(car);
    AutomobileDeviceConfig config;
    pkt->unk8 = 0;
    pkt->unkA = 0;
    pkt->unkB = 0;
    pkt->effect[0] = 0;
    pkt->effect[1] = 0;
    pkt->effect[2] = 0;
    AutomobileDeviceConfig__setDefault(&config);
    {
        VtableEntry *e = car->controller->vt + 4;
        ((void (*)(void *, AutomobileDeviceConfig *))e->fn)((char *)car->controller + e->delta, &config);
    }
    if (st->deviceType == 3) mode = car->spec->isWheelDevice ? 2 : 1;
    s32 alt = func_0034C998(car->course) != 0;
    s32 held = 0;
    s32 state = st->state;
    if (state == 1 || state == 2 || st->hold) held = 1;
    if (held == 1) {
        s32 input = st->input;
        if (st->deviceType == 3) input *= 2;
        s32 level = 0x80 - input / 32;
        if (level < 0) level = 0;
        else if (level >= 0x100) level = 0xFF;
        pkt->level = level;
        return;
    }

    f32 force = 0.0f;
    for (s32 i = 0; i < layout->count; i++) {
        if (isDriven(layout, i)) {
            Wheel *w = WHEEL(car, i);
            f32 load = w->load;
            if (D_008436B0[mode].gripEnabled) {
                f32 x = w->slip;
                f32 grip = D_008436B0[mode].gripBase;
                if (x < 0.0f) x = -x;
                x = 1.0f - x * D_008436B0[mode].gripSlipScale;
                grip += x * D_008436B0[mode].gripSlipGain;
                x = (w->lateralForce[0] + w->lateralForce[1]) / (spec->weight * 0.5f);
                grip += x * D_008436B0[mode].gripLateralGain;
                if (2.0f < grip) grip = 2.0f;
                else if (grip < -1.0f) grip = -1.0f;
                load *= grip;
            }
            force += load;
        }
    }
    force /= spec->weight;
    if (1.0f < force) force = 1.0f;
    else if (force < -1.0f) force = -1.0f;
    if (!alt) force = func_0035A9D0(D_008436B0[mode].curve, 0, force);
    else force = func_0035A9D0(D_008436B0[mode].altCurve, 0, force);

    f32 scale = 1.0f;
    if (st->deviceType == 3) scale = D_008436B0[mode].levelScale[race__readS16At0x0(&config)];
    switch (D_008436B0[mode].tone.limitMode) {
    case 1: {
        f32 limit = !alt ? D_008436B0[mode].gain : D_008436B0[mode].altGain;
        if (limit < force) force = limit;
        else if (force < -limit) force = -limit;
        force *= scale;
        break;
    }
    case 2:
        if (scale < force) force = scale;
        else if (force < -scale) force = -scale;
        force *= !alt ? D_008436B0[mode].gain : D_008436B0[mode].altGain;
        break;
    case 0:
    default:
        force *= !alt ? D_008436B0[mode].gain : D_008436B0[mode].altGain;
        force *= scale;
        break;
    }

    s32 slow = 0;
    if (sqrtf_(st->velocityX * st->velocityX + st->velocityZ * st->velocityZ) < 0x1.1c71c6p-1f) slow = 1;
    s32 assist = 0;
    if (race__readWordFromGlobal0x845BF0()) {
        if (D_00622173 == 2 || (D_00622173 == 1 && slow)) assist = 1;
    }
    if (assist) {
        for (s32 i = 0; i < layout->count; i++) {
            if (isDriven(layout, i)) {
                Wheel *w = WHEEL(car, i);
                s32 id = layout->id[i];
                f32 speed = 0.0f;
                if (race__readWordFromGlobal0x845BF0() == 1) speed = -w->angularSpeed;
                else if (race__readWordFromGlobal0x845BF0() == 2) speed = -(w->angularSpeed - w->steerAngle);
                f32 response = func_0035A9D0(D_008436B0[mode].assistCurve, 0, speed / func_003F7C90(id));
                force += D_008436B0[mode].assistGain * response;
                speed = w->spin;
                force -= speed * D_008436B0[mode].assistDamping;
            }
        }
        if (1.0f < force) force = 1.0f;
        else if (force < -1.0f) force = -1.0f;
    }
    force += (f32)((st->input - st->prevInput) * 60) * D_008436B0[mode].inputRateGain;
    {
        f32 angle = st->angle;
        if (D_008436B0[mode].steerLimit < angle) angle = D_008436B0[mode].steerLimit;
        else if (angle < -D_008436B0[mode].steerLimit) angle = -D_008436B0[mode].steerLimit;
        force += D_008436B0[mode].steerGain * angle;
    }

    /* self-aligning torque: each driven wheel's torque along its heading in the car's frame */
    f32 aligning = 0.0f;
    for (s32 i = 0; i < layout->count; i++) {
        if (isDriven(layout, i)) {
            Mat44 *frame = &st->frame;
            Wheel *w = WHEEL(car, i);
            f32 s = func_0057D1F0(w->steerAngle);
            f32 c = func_0057D2B8(w->steerAngle);
            f32 heading[3], arm[3];
            for (s32 j = 0; j < 3; j++)
                heading[j] = s * frame->m[1][j] - c * ((Vec3 *)&st->frame.m[0][1])->v[j];
            f32 *contact = (f32 *)((char *)car + 0x7D8 + i * 0x34);
            arm[0] = contact[-1];
            arm[1] = -contact[1];
            arm[2] = contact[0];
            f32 dot = 0.0f;
            for (s32 j = 0; j < 3; j++) dot += heading[j] * arm[j];
            aligning += dot * w->aligningTorque;
        }
    }
    f32 casterScale = spec->caster;
    casterScale = (casterScale + 0x1.7ecffep+15f) / 0x1.7ecffep+17f;
    aligning *= casterScale;
    force += aligning * D_008436B0[mode].aligningGain / spec->weight;

    if (slow && !assist) {
        f32 angle = st->angle;
        if (0x1.657182p-4f < angle) angle = 0x1.657182p-4f;
        else if (angle < -0x1.657182p-4f) angle = -0x1.657182p-4f;
        force = angle * 0x1.6eb16ap+2f;
    }
    if (st->deviceType == 3 && !alt) {
        pkt->effect[0] = D_008436B0[mode].tone.effect0;
        pkt->effect[1] = D_008436B0[mode].tone.effect1;
        pkt->effect[2] = D_008436B0[mode].tone.effect2;
    }
    if (1.0f < force) force = 1.0f;
    else if (force < -1.0f) force = -1.0f;

    if (st->deviceType == 3 && race__readS16At0x2(&config)) {
        s32 delta = st->input - st->prevInput;
        Driver *driver = car->player->driver;
        VtableEntry *e = driver->vt + 99;
        if (((s32 (*)(void *))e->fn)((char *)driver + e->delta) > 0)
            delta = st->input - (st->input + st->inputTarget) / 2;
        f32 x = (f32)delta;
        if (x < 0.0f) x = -x;
        f32 gain = func_00359568(D_008436B0[mode].assistTable, x);
        if (delta > 0 && 0.0f < force) force *= gain;
        else if (delta < 0 && force < 0.0f) force *= gain;
    }
    {
        u8 *fade = &st->fadeIn;
        if (*fade) {
            force *= (f32)(30 - *fade) * 0x1.111110p-5f;
            (*fade)--;
        }
    }
    pkt->level = 0x80 - (s32)(force * 127.0f);
}
