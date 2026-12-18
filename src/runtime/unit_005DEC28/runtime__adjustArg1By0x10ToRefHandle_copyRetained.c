#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 runtime__adjustArg1By0x10ToRefHandle_copyRetained(s32 arg0, s32 arg1) {
    mDomNodeHandle__copyRetained(arg0, arg1 + 0x10);
    return arg0;
}
