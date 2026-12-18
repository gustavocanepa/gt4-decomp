#include "gt4/hFloat.h"

extern "C" void func_002FE278(void *, s32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002FC870(void *, s32);

extern "C" void hFloat__op_not(hFloat *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    func_002FE278(boxedResult, ((unsigned)(s32)self->value < 0x1));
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
