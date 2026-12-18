#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00697E58[];
void mModelStream__construct(s32);
void mStreamHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mModelStream__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x2C, 4, D_00697E58);
    mModelStream__construct(temp_v0);
    sp[0] = temp_v0;
    mStreamHandle__initRetained(arg0, sp);
}
