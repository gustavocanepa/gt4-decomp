#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char CameraBase__vtable[];
s32 CameraBase__storeAddress0x688450At0x0(s32 *arg0) {
    *arg0 = (s32)CameraBase__vtable;
}
