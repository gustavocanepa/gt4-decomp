#include "types.h"

extern s32 _impure_ptr;
extern "C" s32 newlib__puts_r(s32 arg0, s32 arg1);

extern "C" s32 func_005A4BD8(s32 arg0) {
    return newlib__puts_r(_impure_ptr, arg0);
}
