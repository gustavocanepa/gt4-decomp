#include "types.h"
#include "gt4/mUndef.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 stl__vector__copy_ctor_0030F740(s32, s32);                    /* extern */
s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mUndef__vtable[];
void mUndef__construct(void *arg0, s32 arg1) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    ((struct mUndef *)arg0)->unk4 = (s32)mUndef__vtable;
    stl__vector__copy_ctor_0030F740(arg0 + 8, arg1);
}
