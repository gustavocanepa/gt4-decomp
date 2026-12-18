/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Per-frame control update of a car from one input frame (inferred). Copies the two input
   words, then (when func_00359510(cfg)->tag == 1) runs its own steering model: the stick angle
   through a spring/damper (+0x65C/+0x660) and a self-aligning steering angle (+0x468, rate
   +0x480) clamped to cfg->limit; other cars steer through func_00348850. Then the pedals: the
   throttle (+0x488) and brake (+0x48C) ramps for digital inputs or the curved analog values,
   the brake/throttle swap for gears 0-2, the handbrake (+0x490), and a launch floor for the
   throttle when func_003F1F98 asks for one.
   Register notes (all decide retail's allocation, not behaviour): the speed blend is compared
   with 1.0 but unused, and both arms of that test are the same; `pos` first holds the blend's
   low end and `scale` is reused for the spring acceleration, as retail reuses its scratch
   variables; the second same-direction test jumps into the first one's body. */
typedef float f32; typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef unsigned char u8; typedef signed char s8;

struct Info { u8 tag, count; };
struct Config {
    char pad0[0x2C]; f32 f2C;
    char pad30[2]; u8 b32;
    char pad33[0x54 - 0x33]; f32 limit;
    char pad58[0x202 - 0x58]; u16 u202;
    char pad204[0x234 - 0x204]; char sub234[0x12];
    u8 b246;
    char pad247[0x2C4 - 0x247]; f32 f2C4;
};
struct Axle { char pad0[0x20]; f32 f20; char pad24[0x10]; f32 f34; char pad38[0x30]; f32 f68; };
struct State {
    char pad0[0x430]; f32 f430;
    char pad434[0x442 - 0x434]; u8 b442;
    char pad443[0x454 - 0x443]; u16 u454; u16 u456; u16 u458; u16 u45A;
    char pad45C[6]; u8 b462; u8 b463; u8 b464; char pad465; s8 s466; u8 b467;
    f32 f468;
    char pad46C[0x480 - 0x46C]; f32 f480;
    char pad484[4]; f32 f488; f32 f48C; f32 f490;
    char pad494[0x4BA - 0x494]; u16 u4BA; u8 b4BC;
    char pad4BD[0x4E8 - 0x4BD]; f32 f4E8; f32 f4EC;
    char pad4F0[0x4FA - 0x4F0]; s16 s4FA;
    char pad4FC[0x514 - 0x4FC]; f32 f514;
    char pad518[0x520 - 0x518]; u8 b520;
    char pad521[0x53C - 0x521]; f32 f53C; f32 f540;
    char pad544[0x56C - 0x544]; f32 f56C;
    char pad570[0x578 - 0x570]; f32 f578; f32 f57C;
    char pad580[4]; f32 f584;
    char pad588[0x65C - 0x588]; f32 f65C; f32 f660;
};
struct Obj {
    char pad0[0x10]; Config *cfg;
    char pad14[0x104 - 0x14]; State st;
};
struct Input { u8 flags; u8 mode; u8 b2; char pad3; s16 steer; char pad6[2]; s16 accel; s16 brake; s16 clutch; s16 handbrake; };
struct Pt { char pad0[0x30]; f32 f30; };

extern "C" Info *func_00359510(Config *);
extern "C" void func_00348850(Obj *, Input *, int);
extern "C" f32 func_0057D118(f32, f32);
extern "C" f32 func_0057D1F0(f32);
extern "C" f32 func_0057D2B8(f32);
extern "C" Pt *race__forwardWordAt0x10_00359F50(Obj *);
extern "C" f32 func_0035A008(f32, f32);
extern "C" f32 func_0035A9D0(void *, f32 *, f32);
extern "C" s32 func_003683A8(Obj *);
extern "C" int func_00368398(void *);
extern "C" s32 func_003F1F98(void *);
extern "C" void func_003481D8(Obj *, Input *, s32);
extern "C" void func_00348368(State *);
extern "C" void func_00348428(State *, Input *);

extern u8 D_00622110[];
extern f32 D_00620268;
extern f32 D_00620270[];
extern f32 D_00843548[];
extern f32 D_00843558[];
extern f32 D_00620730, D_00620734, D_00620738, D_0062073C, D_00620740, D_00620744, D_00620748, D_0062074C;
extern f32 D_00620750, D_00620754, D_00620758, D_0062078C, D_00620790, D_00620794, D_00620798, D_0062079C;
extern f32 D_006207A0;

static inline float sqrt_s(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 scaled(f32 k, f32 x) { return k * x; }

extern "C" void func_00349418(Obj *self, Input *in) {
    State *st = &self->st;
    Config *cfg = self->cfg;
    f32 rate = *(f32 *)((char *)self + 0x54C);
    st->u458 = st->u454;
    st->u45A = st->u456;
    int wheel = 1;
    if (in->mode != 4) wheel = in->mode == 6;
    if (func_00359510(cfg)->tag != 1) {
        func_00348850(self, in, wheel);
    } else {
        f32 pos = D_00620740;
        f32 speedBlend = st->f53C * (1.0f - pos) / D_00620744 + pos;
        s16 rawSteer;
        f32 scale;
        if (speedBlend > 1.0f) {
            rawSteer = in->steer;
            scale = 0x1p-12f;
        } else {
            rawSteer = in->steer;
            scale = 0x1p-12f;
        }
        f32 steerInput = -(f32)rawSteer * scale;
        f32 heading = -func_0057D118(steerInput, 1.0f) - (st->f56C - st->f578);
        f32 targetPos = scaled(D_00620758, heading);
        if (targetPos > 1.0f) targetPos = 1.0f;
        else if (targetPos < -1.0f) targetPos = -1.0f;
        pos = st->f65C;
        scale = (targetPos - pos) * D_00620748 - st->f660 * D_0062074C;
        if ((pos > 0.0f && targetPos < pos) || (pos < 0.0f && pos < targetPos)) scale -= pos * D_00620750;
        st->f660 += scale * rate;
        if (st->f660 > D_00620754) st->f660 = D_00620754;
        else if (st->f660 < -D_00620754) st->f660 = -D_00620754;
        st->f65C = pos + st->f660 * rate;
        if ((pos < targetPos && targetPos < st->f65C) || (targetPos < pos && st->f65C < targetPos)) {
            st->f65C = targetPos;
            st->f660 = 0.0f;
        }
        if (st->f65C > 1.0f) st->f65C = 1.0f;
        else if (st->f65C < -1.0f) st->f65C = -1.0f;

        Axle *axle = (Axle *)((char *)self + 0x164);
        f32 torque = 0.0f;
        int opposite = 1;
        f32 slipSin = func_0057D1F0(st->f56C - st->f578);
        f32 align = func_0057D2B8(st->f56C) * func_0057D1F0(st->f468) * D_00620730 * 0x1.921fb4p+0f;
        torque -= align;
        torque -= axle->f68 * D_00620734 * slipSin;
        torque -= st->f430 * D_00620738 * slipSin;
        f32 lateral = st->f53C * st->f57C / 0x1.399998p+3f;
        f32 err = steerInput - lateral;
        f32 grip = axle->f34;
        f32 wantedAngle = -D_006207A0 * err
                   + grip / func_0035A008(race__forwardWordAt0x10_00359F50(self)->f30, st->f56C - st->f578);
        if (wantedAngle > cfg->limit) wantedAngle = cfg->limit;
        else if (wantedAngle < -cfg->limit) wantedAngle = -cfg->limit;
        f32 angle = st->f468;
        f32 angleDiff = wantedAngle - angle;
        f32 angleSpeed = st->f480;
        if (angleDiff > 0.0f && angleSpeed > 0.0f) {
        sameDirection:
            opposite = 0;
        } else if (angleDiff < 0.0f && angleSpeed < 0.0f) {
            goto sameDirection;
        }
        torque += angleDiff * (opposite ? D_0062078C : D_00620790);
        torque -= angleSpeed * (opposite ? D_00620794 : D_00620798);
        torque -= st->f584 * (axle->f20 / cfg->f2C4) * D_0062073C;
        st->f480 = angleSpeed + torque * rate;
        if (st->f480 > D_0062079C) st->f480 = D_0062079C;
        else if (st->f480 < -D_0062079C) st->f480 = -D_0062079C;
        st->f468 = angle + st->f480 * rate;
        if (st->f468 > cfg->limit) {
            st->f468 = cfg->limit;
            st->f480 = 0.0f;
        } else if (st->f468 < -cfg->limit) {
            st->f468 = -cfg->limit;
            st->f480 = 0.0f;
        }
    }

    u8 gear;
    if (st->s466 != 1 && st->b467 == 0) gear = st->b442;
    else gear = 0;
    u8 flags = in->flags;
    int accelAnalog = 1;
    u16 accel = in->accel;
    if (!(flags & 2)) {
        accelAnalog = 0;
        accel <<= 12;
    }
    u16 brake = in->clutch;
    int brakeAnalog = 1;
    if (!(flags & 8)) {
        brakeAnalog = 0;
        brake <<= 12;
    }
    if (st->u4BA != 0 || st->f53C > 0x1.638e36p+2f) brake = 0;
    if (cfg->b32 == 4) {
        brake = 0;
        if (in->brake > 0) accel = 0;
    }
    switch (gear) {
    case 0:
    case 1:
    case 2:
        if (brake >= accel) {
            accelAnalog = brakeAnalog;
            accel = brake;
        } else {
            brake = 0;
        }
        break;
    case 3:
    case 4:
        break;
    case 5:
        brake = 0;
        break;
    case 6:
        break;
    }
    st->b462 = brake != 0;

    f32 throttle = 0.0f;
    if (!accelAnalog) {
        throttle = st->f488;
        if (accel) {
            throttle += D_00620270[0];
            if (throttle > 1.0f) throttle = 1.0f;
            if (brake == 0) st->b464 = 1;
            else st->b464 = 2;
        } else {
            throttle -= D_00620270[1];
            if (throttle < 0.0f) {
                st->b464 = 0;
                throttle = 0.0f;
            }
            if (st->b464 == 2) st->b462 = 1;
        }
    } else if (accel) {
        throttle = (f32)accel * 0x1p-12f;
        throttle += D_00620268 * (1.0f - throttle);
        if (!wheel && D_00622110[0x11]) {
            f32 goal = throttle;
            throttle = st->f488;
            if (throttle < goal) {
                throttle += D_00620270[0];
                if (goal < throttle) throttle = goal;
            } else if (goal < throttle) {
                throttle -= D_00620270[1];
                if (throttle < goal) throttle = goal;
            }
        }
        st->b464 = 0;
    } else if (st->b464) {
        throttle = st->f488 - D_00620270[1];
        if (throttle <= 0.0f) {
            st->b464 = 0;
            throttle = 0.0f;
        }
        if (st->b464 == 2) st->b462 = 1;
    }
    if (st->b464 == 0 && wheel && !func_003683A8(self)) throttle = func_0035A9D0(D_00843548, 0, throttle);
    st->f488 = throttle;

    if (!(in->flags & 4)) {
        if (in->brake != 0) {
            st->f48C += D_00620270[2];
            if (st->f48C > 1.0f) st->f48C = 1.0f;
        } else {
            st->f48C -= D_00620270[3];
            if (st->f48C < 0.0f) st->f48C = 0.0f;
        }
    } else {
        f32 brakeLevel = (f32)(u16)in->brake * 0x1p-12f;
        if (brakeLevel != 0.0f) brakeLevel += D_00620268 * (1.0f - brakeLevel);
        if (wheel) {
            brakeLevel = func_0035A9D0(D_00843558, 0, brakeLevel);
        } else if (D_00622110[0x11]) {
            f32 goal = brakeLevel;
            brakeLevel = st->f48C;
            if (brakeLevel < goal) {
                brakeLevel += D_00620270[2];
                if (goal < brakeLevel) brakeLevel = goal;
            } else if (goal < brakeLevel) {
                brakeLevel -= D_00620270[3];
                if (brakeLevel < goal) brakeLevel = goal;
            }
        }
        st->f48C = brakeLevel;
    }

    if (st->u4BA == 0) st->b463 = in->b2;
    else st->b463 = 0;

    if (!(in->flags & 0x10)) {
        if (in->handbrake != 0) {
            st->f490 += D_00620270[4];
            if (st->f490 > 1.0f) st->f490 = 1.0f;
        } else {
            st->f490 -= D_00620270[5];
            if (st->f490 < 0.0f) st->f490 = 0.0f;
        }
    } else {
        f32 handLevel = (f32)in->handbrake * 0x1p-12f;
        if (handLevel != 0.0f) handLevel += D_00620268 * (1.0f - handLevel);
        st->f490 = handLevel;
    }

    if (self->cfg->b246 == 4) {
        if (st->b4BC) st->f488 = 0.0f;
        st->f514 = 1.0f;
        return;
    }
    if (func_00368398(self->cfg->sub234)) {
        func_00348368(st);
        func_00348428(st, in);
        return;
    }
    func_003481D8(self, in, gear);
    if (func_003F1F98(self->cfg->sub234)) {
        if (st->f490 < 0x1.999998p-1f
            || sqrt_s(st->f53C * st->f53C + st->f540 * st->f540) >= 0x1.1c71c6p-2f) {
            f32 throttleFloor = ((f32)self->cfg->u202 + 500.0f - (f32)st->s4FA) * 0x1.0624dcp-11f
                      + st->f4EC / (st->f4E8 + st->f4EC);
            if (throttleFloor < 0.0f) throttleFloor = 0.0f;
            else if (throttleFloor > 1.0f) throttleFloor = 1.0f;
            if (st->f488 < throttleFloor) st->f488 = throttleFloor;
            if (in->accel == 0 && in->clutch == 0 && st->b520 == 0) st->b462 = 1;
        }
    }
}
