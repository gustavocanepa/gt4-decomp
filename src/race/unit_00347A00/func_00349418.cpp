/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Updates steering and other controller-derived state at self+0x104.
 * A controller packet selects the steering path; the remaining code normalizes
 * analog requests, ramps digital requests, applies response curves and updates
 * the mode-dependent flags. The layouts below are partial, not recovered class
 * definitions. Unknown field meanings retain their offsets.
 */
#include "types.h"
#define NULL 0

/* Partial controller packet prefix; caller supplies a full 0x20-byte packet. */
struct ApexInput {
    u8 flags;
    u8 mode;
    u8 field002;
    char gap003[0x1];
    s16 value;
    char gap006[0x2];
    u16 field008;
    s16 field00A;
    u16 field00C;
    s16 field00E;
};

/* Provisional views: only fields accessed by this routine are modeled. */
struct ApexMotion {
    char gap000[0x20];
    f32 field020;
    char gap024[0x10];
    f32 field034;
    char gap038[0x30];
    f32 field068;
};

struct ApexOwner {
    char gap000[0x32];
    u8 field032;
    char gap033[0x21];
    f32 limit;
    char gap058[0x1AA];
    u16 field202;
    char gap204[0x42];
    u8 field246;
    char gap247[0x7D];
    f32 field2C4;
};

struct ApexState {
    char gap000[0x60];
    struct ApexMotion motion;
    char gap0CC[0x364];
    f32 field430;
    char gap434[0xE];
    u8 field442;
    char gap443[0x5];
    float rate;
    char gap44C[0x8];
    u16 field454;
    u16 field456;
    u16 field458;
    u16 field45A;
    char gap45C[0x6];
    s8 field462;
    u8 field463;
    u8 field464;
    char gap465[0x1];
    s8 field466;
    u8 field467;
    f32 field468;
    char gap46C[0x14];
    f32 field480;
    char gap484[0x4];
    f32 field488;
    f32 field48C;
    f32 field490;
    char gap494[0x26];
    u16 field4BA;
    u8 field4BC;
    char gap4BD[0x2B];
    f32 field4E8;
    f32 field4EC;
    char gap4F0[0xA];
    s16 field4FA;
    char gap4FC[0x18];
    f32 field514;
    char gap518[0x8];
    u8 field520;
    char gap521[0x1B];
    f32 field53C;
    f32 field540;
    char gap544[0x28];
    f32 field56C;
    char gap570[0x8];
    f32 field578;
    f32 field57C;
    char gap580[0x4];
    f32 field584;
    char gap588[0xD4];
    f32 field65C;
    f32 field660;
};

struct ApexObject {
    char gap000[0x10];
    struct ApexOwner *owner;
    char gap014[0xF0];
    struct ApexState state;
};

struct ApexAux {
    char gap000[0x30];
    float field030;
};

extern "C" {
extern f32 D_00620268;
extern f32 D_00620270;
extern f32 D_00620274;
extern f32 D_00620278;
extern f32 D_0062027C;
extern f32 D_00620280;
extern f32 D_00620284;
extern f32 D_00620730;
extern f32 D_00620734;
extern f32 D_00620738;
extern f32 D_0062073C;
extern f32 D_00620748;
extern f32 D_0062074C;
extern f32 D_00620750;
extern f32 D_00620754;
extern f32 D_00620758;
extern f32 D_0062078C;
extern f32 D_00620790;
extern f32 D_00620794;
extern f32 D_00620798;
extern f32 D_0062079C;
extern f32 D_006207A0;
extern u8 D_00622121;
void func_003481D8(void *, void *, s32);
void func_00348368(void *);
void func_00348850(void *, void *, s32);

u8 *func_00359510(void *);
struct ApexAux *func_00359F50(void *);
f32 func_0035A008(f32, f32);
extern float D_00843548[4];
extern float D_00843558[4];
float func_0035A9D0(void *, float *, float);
s32 func_00368398(void *);
s32 func_003683A8(void *);
s32 func_003F1F98(void *);
float func_0057D118(float, float);
float func_0057D1F0(float);
float func_0057D2B8(float);

void func_00348428(void *, void *);

}
static inline float apex_sqrt(float x) { float y; __asm__("sqrt.s %0,%1" : "=f"(y) : "f"(x)); return y; }

extern "C" { extern f32 D_00620740, D_00620744; }
extern "C" void func_00349418(struct ApexObject *self, struct ApexInput *input) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f12;
    f32 steerError;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 headingSin;
    f32 temp_f21;
    f32 temp_f22;
    f32 headingDeltaCos;
    f32 temp_f24;
    f32 timeStep;
    f32 scaledSteer;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f4;
    f32 ratioBaseOrRate;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f12;
    f32 scaleOrCorrection;
    f32 var_f1_3;
    f32 var_f20;
    f32 var_f2_2;
    f32 var_f3;
    s16 temp_v0_2;
    s32 primaryAnalog;
    s32 secondaryAnalog;
    s32 differentSign;
    s32 mode4Or6;
    s32 ownerType;
    u16 primaryRequest;
    u16 secondaryRequest;
    u8 temp_v0;
    u8 temp_v1;
    u8 var_s2;
    u8 var_v1;
    struct ApexOwner *currentOwner;
    struct ApexState *state;
    struct ApexMotion *motion;
    struct ApexOwner *owner;

    state = &self->state;
    owner = self->owner;
    timeStep = self->state.rate;
    state->field458 = (u16) state->field454;
    state->field45A = (u16) state->field456;
    temp_v0 = input->mode;
    mode4Or6 = 1;
    if (temp_v0 != 4) {
        mode4Or6 = temp_v0 == 6;
    }
    if (*func_00359510(owner) != 1) {
        func_00348850(self, input, mode4Or6);
    } else {
        /* The ratio base and later steering-rate value share one temporary. */
        ratioBaseOrRate = D_00620740;
        f32 ratio = state->field53C * (1.0f - ratioBaseOrRate) / D_00620744 + ratioBaseOrRate;
        /* Both tuning paths now use the same scale; retail retains the comparison. */
        s32 raw;
        if (ratio > 1.0f) {
            raw = input->value;
            scaleOrCorrection = 0x1p-12f;
        } else {
            raw = input->value;
            scaleOrCorrection = 0x1p-12f;
        }
        /* Reuse the correction temporary for the input scale. */
        scaledSteer = -(f32)raw * scaleOrCorrection;
        f32 response = func_0057D118(scaledSteer, 0x1.0000000000000p+0f);
        temp_f12 = state->field56C;
        temp_f7 = state->field578;
        var_f3 = D_00620758 * (-response - (temp_f12 - temp_f7));
        if (var_f3 > 0x1.0000000000000p+0f) {
            var_f3 = 0x1.0000000000000p+0f;
        } else if (var_f3 < -0x1.0000000000000p+0f) {
            var_f3 = -0x1.0000000000000p+0f;
        }
        temp_f4 = state->field65C;
        temp_f6 = state->field660;
        scaleOrCorrection = ((var_f3 - temp_f4) * D_00620748) - (temp_f6 * D_0062074C);
        if (!(temp_f4 > 0x0.0p+0f) || !(var_f3 < temp_f4)) {
            if ((temp_f4 < 0x0.0p+0f) && (temp_f4 < var_f3)) {
                goto block_14;
            }
        } else {
block_14:
            scaleOrCorrection -= temp_f4 * D_00620750;
        }
        temp_f0 = temp_f6 + (scaleOrCorrection * timeStep);
        state->field660 = temp_f0;
        temp_f2 = D_00620754;
        if (temp_f2 < temp_f0) {
            state->field660 = temp_f2;
        } else if (temp_f0 < -temp_f2) {
            state->field660 = -temp_f2;
        }
        temp_f0_2 = temp_f4 + (state->field660 * timeStep);
        state->field65C = temp_f0_2;
        if (((temp_f4 < var_f3) && (var_f3 < temp_f0_2)) || ((var_f3 < temp_f4) && (temp_f0_2 < var_f3))) {
            state->field65C = var_f3;
            state->field660 = 0x0.0p+0f;
        }
        temp_f0_3 = state->field65C;
        if (temp_f0_3 > 1.0f) state->field65C = 1.0f;
        else if (temp_f0_3 < -1.0f) state->field65C = -1.0f;
        motion = &self->state.motion;
        differentSign = 1;
        temp_f24 = 0.0f;
        headingDeltaCos = func_0057D1F0(state->field56C - state->field578);
        headingSin = func_0057D2B8(state->field56C);
        f32 steerCos = func_0057D1F0(state->field468);
        temp_f24 -= headingSin * steerCos * D_00620730 * 0x1.921fb40000000p+0f;
        temp_f24 -= motion->field068 * D_00620734 * headingDeltaCos;
        temp_f24 -= state->field430 * D_00620738 * headingDeltaCos;
        temp_f21 = (state->field53C * state->field57C) / 0x1.3999980000000p+3f;
        temp_f22 = motion->field034;
        f32 lag = scaledSteer - temp_f21;
        var_f0 = (-D_006207A0 * lag) + (temp_f22 / func_0035A008(func_00359F50(self)->field030, state->field56C - state->field578));
        temp_f2_2 = owner->limit;
        if (temp_f2_2 < var_f0) {
            var_f0 = temp_f2_2;
        } else if (var_f0 < -temp_f2_2) {
            var_f0 = -temp_f2_2;
        }
        temp_f5 = state->field468;
        steerError = var_f0 - temp_f5;
        ratioBaseOrRate = state->field480;
        /* Both same-sign cases share the flag clear. The backward edge lets
         * reorg copy the clear into both branch delay slots. */
        if (steerError > 0.0f && ratioBaseOrRate > 0.0f) {
same_sign:
            differentSign = 0;
        } else if (steerError < 0.0f && ratioBaseOrRate < 0.0f) {
            goto same_sign;
        }
        if (differentSign != 0) {
            var_f0_2 = D_0062078C;
        } else {
            var_f0_2 = D_00620790;
        }
        temp_f24 += steerError * var_f0_2;
        if (differentSign != 0) {
            temp_f24 -= ratioBaseOrRate * D_00620794;
        } else {
            temp_f24 -= ratioBaseOrRate * D_00620798;
        }
        temp_f24 -= state->field584 * (motion->field020 / owner->field2C4) * D_0062073C;
        temp_f0_4 = ratioBaseOrRate + temp_f24 * timeStep;
        state->field480 = temp_f0_4;
        temp_f2_3 = D_0062079C;
        if (temp_f2_3 < temp_f0_4) {
            state->field480 = temp_f2_3;
        } else if (temp_f0_4 < -temp_f2_3) {
            state->field480 = -temp_f2_3;
        }
        temp_f1_5 = temp_f5 + (state->field480 * timeStep);
        state->field468 = temp_f1_5;
        var_f0_4 = owner->limit;
        if ((var_f0_4 < temp_f1_5) || (var_f0_4 = -var_f0_4, (temp_f1_5 < var_f0_4))) {
            state->field468 = var_f0_4;
            state->field480 = 0x0.0p+0f;
        }
    }
    /* Select and normalize the paired control requests. */
    var_s2 = (state->field466 != 1 && state->field467 == 0) ? state->field442 : 0;
    temp_v1 = input->flags;
    primaryAnalog = 1;
    primaryRequest = input->field008;
    if (!(temp_v1 & 2)) {
        primaryAnalog = 0;
        primaryRequest = (primaryRequest << 0xC) & 0xFFFF;
    }
    secondaryRequest = input->field00C;
    secondaryAnalog = 1;
    if (!(temp_v1 & 8)) {
        secondaryAnalog = 0;
        secondaryRequest = (secondaryRequest << 0xC) & 0xFFFF;
    }
    if ((state->field4BA != 0) || (state->field53C > 0x1.638e360000000p+2f)) {
        secondaryRequest = 0;
    }
    ownerType = owner->field032;
    if (ownerType == 4) {
        secondaryRequest = 0;
        primaryRequest = (input->field00A > 0) ? 0U : primaryRequest;
    }
    switch (var_s2) {
    case 0: case 1: case 2:
        if (secondaryRequest >= primaryRequest) {
            primaryAnalog = secondaryAnalog;
            primaryRequest = secondaryRequest;
            break;
        }
    case 5:
        secondaryRequest = 0;
        break;
    case 3: case 4: case 6:
        break;
    }
    var_f20 = 0.0f;
    state->field462 = (secondaryRequest != 0);
    if (primaryAnalog == 0) {
        var_f20 = state->field488;
        if (primaryRequest != 0) {
            var_f20 += D_00620270;
            if (var_f20 > 0x1.0000000000000p+0f) {
                var_f20 = 0x1.0000000000000p+0f;
            }
            if (secondaryRequest == 0) {
                state->field464 = 1U;
                var_v1 = 1;
            } else {
                state->field464 = 2U;
                var_v1 = 2;
            }
        } else {
            var_f20 -= D_00620274;
            if (var_f20 < 0x0.0p+0f) {
                state->field464 = 0U;
                var_f20 = 0x0.0p+0f;
            }
            var_v1 = state->field464;
            goto block_104;
        }
        goto block_107;
    }
    if (primaryRequest != 0) {
        var_f20 = (f32) primaryRequest * 0x1.0000000000000p-12f;
        var_f20 += D_00620268 * (1.0f - var_f20);
        if ((mode4Or6 == 0) && (D_00622121 != 0)) {
            temp_f1_6 = var_f20;
            var_f20 = state->field488;
            if (var_f20 < temp_f1_6) {
                var_f20 += D_00620270;
                if (temp_f1_6 < var_f20) {
                    var_f20 = temp_f1_6;
                }
            } else if (temp_f1_6 < var_f20) {
                var_f20 -= D_00620274;
                if (var_f20 < temp_f1_6) {
                    var_f20 = temp_f1_6;
                }
            }
        }
        state->field464 = 0U;
        var_v1 = 0;
        goto block_107;
    }
    var_v1 = state->field464;
    if (var_v1 != 0) {
        var_f20 = state->field488 - D_00620274;
        if (var_f20 <= 0x0.0p+0f) {
            state->field464 = 0U;
            var_f20 = 0x0.0p+0f;
            var_v1 = 0;
block_104: ;
        }
        if (var_v1 == 2) {
            state->field462 = 1;
        }
block_107:
        if (var_v1 == 0) {
            goto block_108;
        }
    } else {
block_108:
        if ((mode4Or6 != 0) && (func_003683A8(self) == 0)) {
            var_f20 = func_0035A9D0(D_00843548, NULL, var_f20);
        }
    }
    state->field488 = var_f20;
    /* Digital inputs ramp toward the endpoints; analog inputs use a response curve. */
    if (!(input->flags & 4)) {
        if (input->field00A != 0) {
            state->field48C += D_00620278;
            var_f0_5 = state->field48C;
            if (var_f0_5 > 1.0f) {
                state->field48C = 1.0f;
            }
        } else {
            state->field48C -= D_0062027C;
            var_f0_5 = state->field48C;
            if (var_f0_5 < 0.0f) {
                state->field48C = 0.0f;
            }
        }
    } else {
        var_f12 = (f32) (u16) input->field00A * 0x1.0000000000000p-12f;
        if (var_f12 != 0x0.0p+0f) {
            var_f12 += D_00620268 * (0x1.0000000000000p+0f - var_f12);
        }
        if (mode4Or6 != 0) {
            var_f12 = func_0035A9D0(D_00843558, NULL, var_f12);
        } else if (D_00622121 != 0) {
            temp_f1_7 = var_f12;
            var_f12 = state->field48C;
            if (var_f12 < temp_f1_7) {
                var_f12 += D_00620278;
                if (temp_f1_7 < var_f12) {
                    var_f12 = temp_f1_7;
                }
            } else if (temp_f1_7 < var_f12) {
                var_f12 -= D_0062027C;
                if (var_f12 < temp_f1_7) {
                    var_f12 = temp_f1_7;
                }
            }
        }
        state->field48C = var_f12;
    }
    if (state->field4BA == 0) {
        state->field463 = (u8) input->field002;
    } else {
        state->field463 = 0U;
    }
    if (!(input->flags & 0x10)) {
        temp_v0_2 = input->field00E;
        if (temp_v0_2 != 0) {
            state->field490 += D_00620280;
            var_f0_6 = state->field490;
            if (var_f0_6 > 1.0f) state->field490 = 1.0f;
        } else {
            state->field490 -= D_00620284;
            var_f0_6 = state->field490;
            if (var_f0_6 < 0.0f) state->field490 = 0.0f;
        }
    } else {
        temp_v0_2 = input->field00E;
        var_f2_2 = 0x1p-12f;
        var_f2_2 *= (f32)temp_v0_2;
        if (var_f2_2 != 0.0f) {
            var_f2_2 += D_00620268 * (1.0f - var_f2_2);
        }
        state->field490 = var_f2_2;
    }
    currentOwner = self->owner;
    if (currentOwner->field246 == 4) {
        if (state->field4BC != 0) {
            state->field488 = 0x0.0p+0f;
        }
        state->field514 = 0x1.0000000000000p+0f;
        return;
    }
    if (func_00368398((char *)currentOwner + 0x234) != 0) {
        func_00348368(state);
        func_00348428(state, input);
        return;
    }
    func_003481D8(self, input, (s32) var_s2);
    if ((func_003F1F98((char *)self->owner + 0x234) != 0) && ((state->field490 < 0x1.9999980000000p-1f) || (temp_f0_5 = state->field53C, temp_f1_8 = state->field540, (apex_sqrt((temp_f0_5 * temp_f0_5) + (temp_f1_8 * temp_f1_8)) >= 0x1.1c71c60000000p-2f)))) {
        temp_f2_4 = state->field4EC;
        var_f1_3 = ((((f32) self->owner->field202 + 0x1.f400000000000p+8f) - (f32) state->field4FA) * 0x1.0624dc0000000p-11f) + (temp_f2_4 / (state->field4E8 + temp_f2_4));
        if (var_f1_3 < 0x0.0p+0f) {
            var_f1_3 = 0x0.0p+0f;
        } else if (var_f1_3 > 0x1.0000000000000p+0f) {
            var_f1_3 = 0x1.0000000000000p+0f;
        }
        if (state->field488 < var_f1_3) {
            state->field488 = var_f1_3;
        }
        if (((s16) input->field008 == 0) && ((s16) input->field00C == 0) && (state->field520 == 0)) {
            state->field462 = 1;
        }
    }
    return;
}
