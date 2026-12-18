#include "types.h"

extern "C" void RaceEventDisplay__clear(s32 arg0);

extern "C" void runtime__adjustArg0By0x18CToRaceEventDisplay_clear(s32 arg0) {
    RaceEventDisplay__clear(arg0 + 0x18C);
}
