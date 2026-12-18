#include "gt4/hFloat.h"
struct VEntry_60 { short delta; short index; float (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline float toFloat(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void func_002FE278(void *, s32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002FC870(void *, s32);

extern "C" void hFloat__op_ge(hFloat *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    float rightValue = toFloat(*argv);
    func_002FE278(boxedResult, rightValue <= self->value);
    if (result != boxedResult) {
        s32 newObject = boxedResult[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        s32 oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_002FC870(boxedResult, 2);
}
