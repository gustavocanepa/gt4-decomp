#include "types.h"

extern s32 _impure_ptr;
extern "C" s32 newlib__putchar_r(s32 arg0, s32 arg1);

extern "C" s32 func_005A4B30(s32 arg0) {
    return newlib__putchar_r(_impure_ptr, arg0);
}
