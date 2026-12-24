/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Speed-driven level update (meaning inferred). Maps the speed t onto 0..1 between 16.67 and 61.1 (mode 0)
 * or 72.2 (other modes), clamps it and feeds it to func_00468478 for the mode's level row. When
 * the owner's virtual check (slot 6) returns 0 with count >= 2 and any of the eight
 * flag bytes is set, the 0x1000 boost for the current band (func_00468458 / 2) is split: a third
 * to the front cell and two thirds to the rear cell; otherwise the front cell gets all of it.
 * Each cell saturates at 0xFFFF, as in func_004682A0. Names are inferred from use. */
#include "types.h"

struct VEntry { s16 delta, index; s32 (*fn)(void *); };

struct Owner {
    char pad0[0xF8A0];
    s32 count;
    char pad1[0x10140 - 0xF8A4];
    VEntry *vtbl;
};

struct Levels {
    u16 level[3][8];
    u16 boost[8];

    s32 front(s32 band) const { return boost[band]; }
    s32 rear(s32 band) const { return boost[band + 4]; }
    void setFront(s32 band, s32 v) { boost[band] = v; }
    void setRear(s32 band, s32 v) { boost[band + 4] = v; }
};

struct Car {
    char pad0[4];
    Owner *owner;
    char pad8[0x5C - 8];
    s8 flags[8];
    char pad64[0x8C - 0x64];
    Levels levels;
};

extern "C" void func_00468478(Car *car, f32 x, s32 mode);
extern "C" s32 func_00468458(Car *car);

extern "C" void func_004684A8(Car *car, s32 mode, f32 t)
{
    f32 lo, hi, x;
    s32 found;
    Owner *owner;
    VEntry *e;
    Levels *lv;
    s32 band;
    s32 amount;
    s32 v;

    if (mode == 0) {
        lo = 0x1.0aaaa8p+4f;
        hi = 0x1.e8e38cp+5f;
    } else {
        lo = 0x1.0aaaa8p+4f;
        hi = 0x1.20e38cp+6f;
    }
    x = (t - lo) * (1.0f / (hi - lo));
    if (x < 0.0f) x = 0.0f;
    else if (1.0f < x) x = 1.0f;
    func_00468478(car, x, mode);
    found = 0;

    owner = car->owner;
    e = &owner->vtbl[6];
    if (e->fn((char *)owner + e->delta) == 0 && owner->count >= 2) {
        u32 i;
        for (i = 0; i < 8; i++) {
            if (car->flags[i]) {
                found = 1;
                break;
            }
        }
    }

    lv = &car->levels;
    band = func_00468458(car) / 2;
    amount = 0x1000;
    if (!found) {
        v = lv->front(band) + amount;
        if (v > 0xFFFF) v = 0xFFFF;
        lv->setFront(band, v);
    } else {
        v = lv->front(band) + amount / 3;
        if (v > 0xFFFF) v = 0xFFFF;
        lv->setFront(band, v);
        v = lv->rear(band) + amount * 2 / 3;
        if (v > 0xFFFF) v = 0xFFFF;
        lv->setRear(band, v);
    }
}
