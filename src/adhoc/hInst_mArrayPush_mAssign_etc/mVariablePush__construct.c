#include "types.h"
#include "gt4/mVariablePush.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 stl__vector__copy_ctor_0030F740(s32, s32);                    /* extern */
s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mVariablePush__vtable[];
s32 mVariablePush__construct(void *arg0, s32 arg1) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    ((struct mVariablePush *)arg0)->unk4 = (s32)mVariablePush__vtable;
    stl__vector__copy_ctor_0030F740(arg0 + 8, arg1);
    ((struct mVariablePush *)arg0)->unk18 = -1;
}
