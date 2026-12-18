#include "gt4/RaceBattleTachometer.h"
extern "C" void *RaceBarMeter__construct(void *arg0);
extern "C" char RaceBattleTachometer__vtable[];

extern "C" void RaceBattleTachometer__construct(struct RaceBattleTachometer *arg0)
{
    RaceBarMeter__construct(arg0);
    arg0->unk14 = RaceBattleTachometer__vtable;
}
