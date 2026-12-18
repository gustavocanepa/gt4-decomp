#include "gt4/hInt.h"
struct VEntry { short delta; short index; s32 (*fn)(void *); };
struct VObj { char pad0[4]; char *vtbl; };
static inline s32 toInt(char *o) {
    VEntry *e = (VEntry *)(((VObj *)o)->vtbl + 0x58);
    return e->fn(o + e->delta);
}
extern "C" float func_0057D6C0(float, float);
extern "C" void func_002FE278(void *, s32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002FC870(void *, s32);

extern "C" void hInt__op_pow(hInt *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    s32 rightValue = toInt(*argv);
    func_002FE278(boxedResult, (s32)func_0057D6C0((float)self->value, (float)rightValue));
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
