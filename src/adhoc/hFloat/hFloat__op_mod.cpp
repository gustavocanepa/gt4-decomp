#include "gt4/hFloat.h"

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 toFloat(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" f32 func_0057D788(f32, f32);
extern "C" void func_002F9360(void *, f32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002F7B68(void *, s32);

extern "C" void hFloat__op_mod(hFloat *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    toFloat(*argv);
    func_002F9360(boxedResult, func_0057D788(self->value, toFloat(*argv)));
    if (result != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_002F7B68(boxedResult, 0x2);
}
