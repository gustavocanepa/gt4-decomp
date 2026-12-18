#include "types.h"

extern "C" s32 alignUpTo16(s32 arg0);

extern "C" s32 race__pass5AsArg0ToAlignUpTo16(void) {
    return alignUpTo16(5);
}
