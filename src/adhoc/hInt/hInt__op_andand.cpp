#include "gt4/hInt.h"

struct RefCounter;

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 toInt(VObj_58 *o) {
    VEntry_58 *e = o->vtbl + 11;  /* slot 11: offset 0x58 */
    return e->fn((char *)o + e->delta);
}

extern "C" void func_002FC870(void *arg0, s32 arg1);
extern "C" void func_002FE278(void *arg0, void *arg1);
extern "C" void func_003285A8(RefCounter *p);
extern "C" void func_003285F8(RefCounter *p);

extern "C" void hInt__op_andand(hInt *self, s32 *result, void *left, s32 argc, VObj_58 **argv) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    s32 flag = 0;

    if (self->value != 0) {
        flag = toInt(*argv) != 0;
    }
    func_002FE278(boxedResult, (void *)flag);
    if (result != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            func_003285A8((RefCounter *)newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            func_003285F8((RefCounter *)oldObject);
        }
        *result = newObject;
    }
    func_002FC870(boxedResult, 0x2);
}
