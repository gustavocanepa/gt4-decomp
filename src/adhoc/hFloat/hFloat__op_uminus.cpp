#include "gt4/hFloat.h"

extern "C" void func_002F9360(void *, f32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002F7B68(void *, s32);

extern "C" void hFloat__op_uminus(hFloat *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    s32 oldObject;
    func_002F9360(boxedResult, -self->value);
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
