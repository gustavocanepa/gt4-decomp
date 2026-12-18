#include "gt4/hInt.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 toInt(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void func_002FE278(void *, s32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002FC870(void *, s32);

extern "C" void hInt__op_eq(hInt *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    func_002FE278(boxedResult, ((unsigned)(self->value ^ toInt(*argv)) < 0x1));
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
    func_002FC870(boxedResult, 0x2);
}
