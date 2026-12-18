#include "types.h"

extern "C" s32 alignUpTo16(s32 arg0);
extern "C" s32 race__pass1208AsArg0ToAlignUpTo16(s32 arg0);

extern "C" s32 func_00435A70(s32 arg0) {
    return alignUpTo16(race__pass1208AsArg0ToAlignUpTo16(arg0 + 0x7D08) + 0x7D1C);
}
