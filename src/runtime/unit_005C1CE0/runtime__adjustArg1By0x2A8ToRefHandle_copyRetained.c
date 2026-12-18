#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void *runtime__adjustArg1By0x2A8ToRefHandle_copyRetained(void *arg0, s32 arg1) {
    mCarGarageHandle__copyRetained(arg0, arg1 + 0x2A8);
    return arg0;
}
