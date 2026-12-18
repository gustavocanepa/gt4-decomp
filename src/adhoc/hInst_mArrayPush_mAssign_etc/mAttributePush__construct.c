#include "types.h"
#include "gt4/mAttributePush.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__initWordAt0x0AndPointerAt0x4_00328420();                            /* extern */

extern char mAttributePush__vtable[];
s32 mAttributePush__construct(struct mAttributePush *arg0, s32 *arg1) {
    RefCounter__initWordAt0x0AndPointerAt0x4_00328420();
    arg0->unk4 = (s32)mAttributePush__vtable;
    arg0->unk8 = (s32) *arg1;
}
