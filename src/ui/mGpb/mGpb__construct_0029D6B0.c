#include "types.h"
#include "gt4/mGpb.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 ui__adjustArg0By0x10_0029DED8(void *, s32);                 /* extern */
s32 hObject__structor_0();                            /* extern */
s32 engine__clearWordPairAt0x4And0x0_0048F270(s32);                         /* extern */

extern char mGpb__vtable[];
void mGpb__construct_0029D6B0(void *arg0, s32 arg1) {
    hObject__structor_0();
    ((struct mGpb *)arg0)->unk4_s32 = (s32)mGpb__vtable;
    engine__clearWordPairAt0x4And0x0_0048F270(arg0 + 0x10);
    ui__adjustArg0By0x10_0029DED8(arg0, arg1);
}
