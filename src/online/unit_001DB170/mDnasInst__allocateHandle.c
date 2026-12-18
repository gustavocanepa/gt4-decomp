#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00695930[];
void mDnasInst__construct(s32);
void RefHandle__initRetained_00309348(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mDnasInst__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x1C, 4, D_00695930);
    mDnasInst__construct(temp_v0);
    sp[0] = temp_v0;
    RefHandle__initRetained_00309348(arg0, sp);
}
