#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00697768[];
void mFunctionEvent__structor_0(s32, s32, s32);
void mEventHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void func_0020D868(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x34, 4, D_00697768);
    mFunctionEvent__structor_0(temp_v0, arg1, 0);
    sp[0] = temp_v0;
    mEventHandle__initRetained(arg0, sp);
}
