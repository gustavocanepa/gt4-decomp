#include "types.h"

extern s32 D_00618320;
extern s32 D_0061831C;

extern "C" void startup__adjustArg0By0x38(s32 arg0);

extern "C" void func_00104010(void) {
    if (D_00618320 != 0) {
        D_00618320 = 0;
        startup__adjustArg0By0x38(D_0061831C);
    }
}
