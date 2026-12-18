#include "types.h"

extern "C" void RaceMessageDisplay__clear(s32 arg0);

extern "C" void runtime__adjustArg0By0x3CToRaceMessageDisplay_clear(s32 arg0) {
    RaceMessageDisplay__clear(arg0 + 0x3C);
}
