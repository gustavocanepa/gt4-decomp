#include "types.h"
#include "gt4/mModuleDefine.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 stl__vector__copy_ctor_0030F740(s32, s32);                    /* extern */
s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mModuleDefine__vtable[];
void mModuleDefine__construct(void *arg0, s32 arg1) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    ((struct mModuleDefine *)arg0)->unk4 = (s32)mModuleDefine__vtable;
    stl__vector__copy_ctor_0030F740(arg0 + 8, arg1);
    ((struct mModuleDefine *)arg0)->unk18 = 0;
}
