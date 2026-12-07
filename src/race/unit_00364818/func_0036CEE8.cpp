#include "types.h"

struct Obj;
struct Obj00353EB8;

/* Computes a controller effect byte from per-wheel contributions and a
 * state-dependent shake term. Layouts and physical meanings are provisional.
 * The wheel table and packet storage are borrowed from the existing car;
 * neither is allocated or freed here. Keep separate packet accessor calls
 * on the disabled path, as in the original.
 */
struct RumbleWheelLayout {
    u8 unk0, count;
    char pad2[0x3A];
    s8 driven[16];
};

struct RumbleWheel { // 0xEC-byte stride
    char pad0[0x38];
    f32 speed38;
    char pad3C[0xC];
    f32 slip48;
    char pad4C[0x24];
    f32 force70, force74;
    char pad78[0x89 - 0x78];
    u8 surface89;
    char pad8A[0xA0 - 0x8A];
    f32 loadA0;
    char padA4[0xEC - 0xA4];
};

struct RumbleState { // at car + 0x104
    char pad0[0x466];
    u8 state, hold;
    char pad468[0x4BC - 0x468];
    u8 skipWheelEffects;
    char pad4BD[0x53C - 0x4BD];
    f32 scale53C;
    char pad540[0x610 - 0x540];
    f32 shake610;
};

struct RumbleCar {
    char pad0[0x10];
    Obj *spec;
    char pad14[0x104 - 0x14];
    RumbleState state;
};

struct RumbleBytes {
    s8 effect0, effect1;
};

extern "C" void *func_00359510(Obj *);
extern "C" s32 func_00353EB8(Obj00353EB8 *);
static inline bool isDriven(RumbleWheelLayout *layout, int i, int wheelCount) {
    return i < wheelCount && layout->driven[i] > 0;
}

extern "C" void func_0036CEE8(void *car) {
    RumbleCar *self = (RumbleCar *)car;
    RumbleState *state = &self->state;
    RumbleWheelLayout *layout = (RumbleWheelLayout *)func_00359510(self->spec);
    RumbleWheel *wheel;

    if ((unsigned)(state->state - 1) < 2 || state->hold) {
        ((RumbleBytes *)func_00353EB8((Obj00353EB8 *)self))->effect1 = 0;
        ((RumbleBytes *)func_00353EB8((Obj00353EB8 *)self))->effect0 = 0;
        return;
    }

    int drivenCount = 0;
    float forceSum = 0;
    int i = 0;
    unsigned char wheelCount = layout->count;
    float loadEffect = 0;
    float slipEffect = 0;
    float shakeEffect = 0;
    float otherForceSum = 0;
    float speedSquaredSum = 0;

    for (; i < wheelCount; i++) {
        wheel = (RumbleWheel *)((char *)self + 0x164) + i;
        if (layout->driven[i] > 0) {
            drivenCount++;
            speedSquaredSum += wheel->speed38 * wheel->speed38;
            forceSum += wheel->force70;
            otherForceSum += wheel->force74;
        }
    }

    if (drivenCount)
        forceSum *= speedSquaredSum / (float)drivenCount + 0x1.999998p-4f;
    if (forceSum < 0)
        forceSum = -forceSum;
    forceSum *= 0x1.54fdf2p-11f;
    if (forceSum > 0x1.54fdf2p-2f)
        forceSum = 0x1.54fdf2p-2f;

    otherForceSum /= 0x1.323ffep+14f;
    otherForceSum *= otherForceSum;
    if (otherForceSum > 0x1.54fdf2p-2f)
        otherForceSum = 0x1.54fdf2p-2f;

    float baseEffect = forceSum + otherForceSum;
    if (state->shake610 > 0.01f)
        shakeEffect = state->shake610 * 8.0f + 0.25f;

    int j = 0;
    if (wheelCount) {
        do {
            wheel = (RumbleWheel *)((char *)self + 0x164) + j;
            if (state->skipWheelEffects)
                continue;
            if (wheel->loadA0 > 0) {
                float t = wheel->loadA0 / 0x1.323ffep+14f;
                if (t > 1.0f)
                    t = 1.0f;
                loadEffect += t;
            }
            if (!isDriven(layout, j, wheelCount))
                continue;
            int k = wheel->surface89;
            if (k == 1 || k == 10 || k == 11 || k == 21) {
                float t = wheel->slip48 / 0x1.6f7ffep+11f *
                          (state->scale53C * 0.015625f);
                if (t < 0)
                    t = -t;
                if (t > 0.25f)
                    t = 0.25f;
                slipEffect += t;
            }
        } while (++j < wheelCount);
    }

    // Keep the nested maximum: its two paths merge after register allocation.
    float effect = loadEffect + slipEffect;
    if (effect < baseEffect) {
        if (baseEffect < shakeEffect)
            effect = shakeEffect;
        else
            effect = baseEffect;
    } else if (effect < shakeEffect) {
        effect = shakeEffect;
    }

    int level = (int)(effect * 256.0f);
    if (level >= 0x80)
        level = 0x7F;
    ((RumbleBytes *)func_00353EB8((Obj00353EB8 *)self))->effect1 = level;
}
