#include "types.h"

extern "C" void RaceEventDisplay__addEvent(s32 arg0);

extern "C" void runtime__adjustArg0By0x18CToRaceEventDisplay_addEvent(s32 arg0) {
    RaceEventDisplay__addEvent(arg0 + 0x18C);
}
