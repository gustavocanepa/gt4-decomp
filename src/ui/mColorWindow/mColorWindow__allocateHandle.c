#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069AD78[];
void mColorWindow__construct(s32);
void mCompositeHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mColorWindow__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x100, 4, D_0069AD78);
    mColorWindow__construct(temp_v0);
    sp[0] = temp_v0;
    mCompositeHandle__initRetained(arg0, sp);
}
