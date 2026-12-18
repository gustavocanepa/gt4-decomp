#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069D9F8[];
void hInt__ctor(s32, s32);
void RefHandle__initRetained_00309348(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void func_002FE2E0(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x14, 4, D_0069D9F8);
    hInt__ctor(temp_v0, 0);
    sp[0] = temp_v0;
    RefHandle__initRetained_00309348(arg0, sp);
}
