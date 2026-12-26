/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
#include "race/driver_animation.h"

extern "C" void func_00386950(Driver *, Car *) throw();
extern "C" s32 func_00386C70(Driver *, Car *);

extern "C" void func_00386BF8(Driver *arg0, Car *arg1) {
    for (s32 i = 0; i < func_00386C70(arg0, arg1); i++)
        func_00386950(&arg0[i], arg1);
}
