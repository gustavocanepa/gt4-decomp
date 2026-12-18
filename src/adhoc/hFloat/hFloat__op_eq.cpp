#include "gt4/hFloat.h"
struct VEntry_60 { short delta; short index; float (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline float toFloat(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void hFloat__op_eq(hFloat *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    float rightValue = toFloat(*argv);
    adhoc__boxInt(boxedResult, self->value == rightValue);
    if (result != boxedResult) {
        s32 newObject = boxedResult[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        s32 oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    HInt__dtor(boxedResult, 2);
}
