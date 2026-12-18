#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

void func_005E6598(void *arg0, s32 arg1, s32 arg2) {
    s8 sp[0x10];
    MVectorReader__initWordAt0x4AndPointerAt0x0(sp, M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 4) + (arg2 * 8));
    func_0024DB78(sp, arg1);
    MVectorReader__dtor(sp, 2);
}
