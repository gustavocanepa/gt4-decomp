#include "types.h"

extern "C" void RaceMessageDisplay__show(s32 arg0);

extern "C" void runtime__adjustArg0By0x3CToRaceMessageDisplay_show(s32 arg0) {
    RaceMessageDisplay__show(arg0 + 0x3C);
}
