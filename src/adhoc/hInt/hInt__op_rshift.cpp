#include "gt4/hInt.h"
struct VEntry { short delta; short index; s32 (*fn)(void *); };
struct VObj { char pad0[4]; char *vtbl; };
static inline s32 toInt(char *o) {
    VEntry *e = (VEntry *)(((VObj *)o)->vtbl + 0x58);
    return e->fn(o + e->delta);
}
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void hInt__op_rshift(hInt *self, s32 *result, s32 *left, s32 argc, char **argv) {
    s32 boxedResult[4];
    s32 rightValue = toInt(*argv);
    adhoc__boxInt(boxedResult, self->value >> rightValue);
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
