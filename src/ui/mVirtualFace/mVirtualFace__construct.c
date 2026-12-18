#include "types.h"
#include "gt4/mVirtualFace.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 mWidget__structor_0();                            /* extern */
s32 RefHandle__initEmpty_002FA120(s32);                         /* extern */
s32 RefHandle__initEmpty_0030BB18(void *);                      /* extern */

extern char mVirtualFace__vtable[];
void mVirtualFace__construct(void *arg0) {
    mWidget__structor_0();
    ((struct mVirtualFace *)arg0)->unk4 = (s32)mVirtualFace__vtable;
    RefHandle__initEmpty_002FA120(arg0 + 0xA0);
    RefHandle__initEmpty_0030BB18(arg0 + 0xA4);
}
