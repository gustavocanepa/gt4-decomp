#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__adjustArg1By0x10ToNumerical_Math_Quaternion_rotate(s32 arg0, s32 arg1) {
    Numerical_Math__Quaternion__rotate(arg0, arg1 + 0x10);
    return arg0;
}
