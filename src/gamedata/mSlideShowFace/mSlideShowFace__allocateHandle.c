#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00692D90[];
void mSlideShowFace__construct(s32);
void mWidgetHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mSlideShowFace__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x1F54, 4, D_00692D90);
    mSlideShowFace__construct(temp_v0);
    sp[0] = temp_v0;
    mWidgetHandle__initRetained(arg0, sp);
}
