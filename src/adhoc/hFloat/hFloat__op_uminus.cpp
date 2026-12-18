#include "gt4/hFloat.h"

extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

extern "C" void hFloat__op_uminus(hFloat *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    adhoc__boxFloat(boxedResult, -self->value);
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
