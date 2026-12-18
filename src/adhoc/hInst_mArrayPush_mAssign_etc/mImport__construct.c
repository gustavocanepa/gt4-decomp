#include "types.h"
#include "gt4/mImport.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 stl__vector__copy_ctor_0030F740(s32, s32);                    /* extern */
s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mImport__vtable[];
s32 mImport__construct(void *arg0, s32 arg1, s32 *arg2) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    ((struct mImport *)arg0)->unk4 = (s32)mImport__vtable;
    stl__vector__copy_ctor_0030F740(arg0 + 8, arg1);
    ((struct mImport *)arg0)->unk18 = (s32) *arg2;
}
