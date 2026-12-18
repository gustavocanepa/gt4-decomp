#include "types.h"

extern "C" s32 alignUpTo16(s32 arg0) {
    return (arg0 + 0xF) & ~0xF;
}
