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

extern "C" void func_002FE278(void *arg0, s32 arg1);
extern "C" void func_002FC870(void *arg0, s32 arg1);
extern "C" void func_003285A8(RefCounter *p);
extern "C" void func_003285F8(RefCounter *p);

static inline f32 toFloat(OperandObject *obj) {
    VEntry *e = obj->vtbl + 12;
    return e->fn((char *)obj + e->delta);
}
extern "C" void hFloat__op_oror(hFloat *self, RefCounter **result, s32 *left, s32 argc, OperandHandle *argv) {
    RefCounter *boxedResult[4];
    s32 v = 0;
    if (self->value != 0.0f || toFloat(argv->obj) != 0.0f) v = 1;
    func_002FE278(boxedResult, v);
    if (result != boxedResult) {
        RefCounter *newObject = boxedResult[0];
        if (newObject != 0) func_003285A8(newObject);
        RefCounter *oldObject = *result;
        if (oldObject != 0) func_003285F8(oldObject);
        *result = newObject;
    }
    func_002FC870(boxedResult, 2);
}
