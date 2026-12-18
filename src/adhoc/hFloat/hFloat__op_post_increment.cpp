#include "gt4/hFloat.h"

extern "C" void func_002F9360(void *, f32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);
extern "C" void func_002F7B68(void *, s32);

extern "C" void hFloat__op_post_increment(hFloat *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    func_002F9360(boxedResult, self->value);
    self->value = self->value + 1.0f;
    if (result != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        if (*result != 0) {
            func_003285F8(*result);
        }
        *result = newObject;
    }
    func_002F7B68(boxedResult, 0x2);
}
