#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void *ui__adjustArg1By0x118ToRefHandle_copyRetained(void *arg0, s32 arg1) {
    hFunctionObjectHandle__copyRetained(arg0, arg1 + 0x118);
    return arg0;
}
