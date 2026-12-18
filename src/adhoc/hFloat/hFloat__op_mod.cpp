#include "gt4/hFloat.h"

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 toFloat(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" f32 func_0057D788(f32, f32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

extern "C" void hFloat__op_mod(hFloat *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    toFloat(*argv);
    adhoc__boxFloat(boxedResult, func_0057D788(self->value, toFloat(*argv)));
    if (result != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    HFloat__dtor(boxedResult, 0x2);
}
