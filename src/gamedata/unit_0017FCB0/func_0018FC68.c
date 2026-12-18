#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void mOption__structor_1(s32, s32);
void RefHandle__initRetained_00309348(s32, s32 *);
s32 malloc(s32);
void func_0018FC68(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = malloc(0x16D0);
    mOption__structor_1(temp_v0, arg1);
    sp[0] = temp_v0;
    RefHandle__initRetained_00309348(arg0, sp);
}
