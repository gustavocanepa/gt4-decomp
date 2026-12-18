#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void mCarGarageHandle__destroy(void *, s32);
void mCarGarage__initHandleFromCast(void *);
s32 gamedata__readWordAt0x14_00147D80(s32);
void func_00343A58(s32);
void MCarGarage__refreshBody(void) {
    s32 sp[4];
    s32 temp_s0;
    mCarGarage__initHandleFromCast(sp);
    temp_s0 = gamedata__readWordAt0x14_00147D80(sp[0]) + 0x4A0;
    mCarGarageHandle__destroy(sp, 2);
    func_00343A58(temp_s0);
}
