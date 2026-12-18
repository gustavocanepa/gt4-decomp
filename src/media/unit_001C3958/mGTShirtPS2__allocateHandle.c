#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00693C80[];
void mGTShirtPS2__construct(s32);
void mEyetoyImageProcessorHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mGTShirtPS2__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x32C, 4, D_00693C80);
    mGTShirtPS2__construct(temp_v0);
    sp[0] = temp_v0;
    mEyetoyImageProcessorHandle__initRetained(arg0, sp);
}
