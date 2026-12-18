#include "types.h"

extern "C" s32 malloc(s32 arg0);

extern "C" s32 libstream__forwardSecondArgumentToMalloc(s32 arg0, s32 arg1) {
    return malloc(arg1);
}
