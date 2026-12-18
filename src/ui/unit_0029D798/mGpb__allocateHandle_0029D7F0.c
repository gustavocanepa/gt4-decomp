#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069B5F0[];
void mGpb__construct_0029D6B0(s32, s32);
void RefHandle__initRetained_00309348(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mGpb__allocateHandle_0029D7F0(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x18, 4, D_0069B5F0);
    mGpb__construct_0029D6B0(temp_v0, arg1);
    sp[0] = temp_v0;
    RefHandle__initRetained_00309348(arg0, sp);
}
