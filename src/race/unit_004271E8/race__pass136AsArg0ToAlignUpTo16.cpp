#include "types.h"

extern "C" void alignUpTo16(s32 arg0);

extern "C" void race__pass136AsArg0ToAlignUpTo16(void) {
    alignUpTo16(0x88);
}
