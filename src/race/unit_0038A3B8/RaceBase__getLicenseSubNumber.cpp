#include "types.h"

extern s32 newlib__atoi(s32 a0);

extern "C" s32 RaceBase__getLicenseSubNumber(s32 arg0) {
    return newlib__atoi(arg0 + 5);
}
