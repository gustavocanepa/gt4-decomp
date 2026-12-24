#include "types.h"

extern "C" void func_00577F80();
extern "C" s32 func_00578290(s32);
extern "C" s32 func_005ADCE0(s32 arg0);

extern "C" void func_00578500(s32 handle) {
    s32 s0 = func_00578290(handle);
    if (s0 != -1) {
        while (func_005ADCE0(s0) == -1) {
            func_00577F80();
        }
    }
}
