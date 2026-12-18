#include "gt4/hFloat.h"

extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void hFloat__op_not(hFloat *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    adhoc__boxInt(boxedResult, ((unsigned)(s32)self->value < 0x1));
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
    HInt__dtor(boxedResult, 0x2);
}
