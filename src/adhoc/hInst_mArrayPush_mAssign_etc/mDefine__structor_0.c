#include "types.h"
#include "gt4/mDefine.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mDefine__vtable[];
s32 mDefine__structor_0(struct mDefine *arg0, s32 *arg1) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    arg0->unk4 = (s32)mDefine__vtable;
    arg0->unk8 = (s32) *arg1;
}
