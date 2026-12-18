#include "types.h"

extern "C" char D_0069ECB8[];
extern "C" s32 adhoc__allocateAligned(s32 arg0, s32 arg1, char *arg2);

extern "C" s32 func_005F2720(s32 arg0) {
    return adhoc__allocateAligned(arg0, 4, D_0069ECB8);
}
