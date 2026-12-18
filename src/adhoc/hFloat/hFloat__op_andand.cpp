#include "gt4/hFloat.h"

struct RefCounter;

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 toFloat(VObj_60 *o) {
    VEntry_60 *e = o->vtbl + 12;  /* slot 12: offset 0x60 */
    return e->fn((char *)o + e->delta);
}

extern "C" void func_002FC870(void *arg0, s32 arg1);
extern "C" void func_002FE278(void *arg0, void *arg1);
extern "C" void func_003285A8(RefCounter *p);
extern "C" void func_003285F8(RefCounter *p);

extern "C" void hFloat__op_andand(hFloat *self, s32 *result, void *left, s32 argc, VObj_60 **argv) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    s32 flag = 0;
    s32 *dst = result;

    if (self->value != 0.0f) {
        if (toFloat(*argv) != 0.0f) {
            flag = 1;
        }
    }
    func_002FE278(boxedResult, (void *)flag);
    if (dst != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            func_003285A8((RefCounter *)newObject);
        }
        oldObject = *dst;
        if (oldObject != 0) {
            func_003285F8((RefCounter *)oldObject);
        }
        *dst = newObject;
    }
    func_002FC870(boxedResult, 0x2);
}
