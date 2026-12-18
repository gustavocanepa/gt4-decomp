#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069D5B0[];
void hArray__construct_002EF8E8(s32, s32);
void RefHandle__initRetained_00309348(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void hArray__allocateHandle_002EFC48(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x24, 4, D_0069D5B0);
    hArray__construct_002EF8E8(temp_v0, arg1);
    sp[0] = temp_v0;
    RefHandle__initRetained_00309348(arg0, sp);
}
