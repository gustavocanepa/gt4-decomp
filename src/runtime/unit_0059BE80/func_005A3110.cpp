#include "types.h"

extern s32 _impure_ptr;
extern "C" s32 libstream__forwardSecondArgumentToFree(s32 arg0, s32 arg1);

extern "C" s32 func_005A3110(s32 arg0) {
    return libstream__forwardSecondArgumentToFree(_impure_ptr, arg0);
}
