#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069D808[];
void hFileIO__construct(s32, s32);
void hIOHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void hFileIO__allocateHandle(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0xFC, 4, D_0069D808);
    hFileIO__construct(temp_v0, arg1);
    sp[0] = temp_v0;
    hIOHandle__initRetained(arg0, sp);
}
