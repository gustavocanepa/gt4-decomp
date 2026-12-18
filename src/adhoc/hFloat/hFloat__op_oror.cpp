/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "gt4/hFloat.h"

struct RefCounter;
struct VEntry {
    s16 delta;
    s16 pad;
    f32 (*fn)(void *);
};
struct OperandObject {
    char pad0[4];
    VEntry *vtbl;
};
struct OperandHandle {
    OperandObject *obj;
};

extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

static inline f32 toFloat(OperandObject *obj) {
    VEntry *e = obj->vtbl + 12;
    return e->fn((char *)obj + e->delta);
}
extern "C" void hFloat__op_oror(hFloat *self, RefCounter **result, s32 *left, s32 argc, OperandHandle *argv) {
    RefCounter *boxedResult[4];
    s32 v = 0;
    if (self->value != 0.0f || toFloat(argv->obj) != 0.0f) v = 1;
    adhoc__boxInt(boxedResult, v);
    if (result != boxedResult) {
        RefCounter *newObject = boxedResult[0];
        if (newObject != 0) RefCounter__retain(newObject);
        RefCounter *oldObject = *result;
        if (oldObject != 0) RefCounter__release(oldObject);
        *result = newObject;
    }
    HInt__dtor(boxedResult, 2);
}
