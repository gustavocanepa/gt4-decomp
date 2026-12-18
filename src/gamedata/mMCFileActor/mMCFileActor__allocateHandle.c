#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00690CE0[];
void mMCFileActor__construct(s32);
void mFadeActorHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mMCFileActor__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x80, 4, D_00690CE0);
    mMCFileActor__construct(temp_v0);
    sp[0] = temp_v0;
    mFadeActorHandle__initRetained(arg0, sp);
}
