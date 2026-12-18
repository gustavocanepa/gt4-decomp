#include "types.h"

struct RefCounter;

struct VEntry {
    s16 delta;
    s16 index;
    f32 (*fn)(void *);
};

/* Layout backed by include/gt4/mWidget.h: slot 12 (0x60 / 8) */
struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 *ui__add0x44ToInput_0025BF60(s32 arg0);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, float fparg0);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MWidget__get_minimum_width(s32 *arg0, void *arg1, s32 arg2, void **arg3) {
    s32 buf[4];
    f32 *s2;
    s32 newVal;
    s32 oldVal;

    mWidget__initHandleFromCast(buf, arg1);
    s2 = ui__add0x44ToInput_0025BF60(buf[0]);
    mWidgetHandle__destroy(buf, 2);
    if (arg2 == 0) {
        adhoc__boxFloat(buf, *s2);
        if (arg0 != buf) {
            newVal = buf[0];
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(buf, 2);
    } else if (arg2 == 1) {
        VObj *o = (VObj *)arg3[0];
        VEntry *e = &o->vtbl[12];
        *s2 = e->fn((char *)o + e->delta);
    }
}
