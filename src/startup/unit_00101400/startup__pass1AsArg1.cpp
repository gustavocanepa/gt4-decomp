#include "types.h"

extern "C" s32 func_001236A0(s32 arg0, s32 arg1);

extern "C" s32 startup__pass1AsArg1(s32 arg0) {
    return func_001236A0(arg0, 1);
}
