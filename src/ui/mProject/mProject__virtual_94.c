#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void mManagerHandle__destroy(void *, s32);
void func_002117A0(void *);
s32 ui__readWordAt0x20_00213158(s32);
void func_0025A810(s32, void *);
void mWindowContextHandle__destroy(void *, s32);
void mWindowContextPS2__allocateHandle(void *, s32, s32);
void mProject__virtual_94(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_s0;
    func_002117A0(sp);
    temp_s0 = ui__readWordAt0x20_00213158(sp[0]);
    mManagerHandle__destroy(sp, 2);
    mWindowContextPS2__allocateHandle(sp, temp_s0, arg1);
    func_0025A810(arg1, sp);
    mWindowContextHandle__destroy(sp, 2);
}
