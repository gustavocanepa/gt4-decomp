#include "gt4/RaceDisplayCheckPointEvent.h"
extern "C" void *RaceDisplayLapTimeEvent__construct(void *arg0);
extern "C" char RaceDisplayCheckPointEvent__vtable[];

extern "C" void RaceDisplayCheckPointEvent__construct(struct RaceDisplayCheckPointEvent *arg0)
{
    RaceDisplayLapTimeEvent__construct(arg0);
    arg0->unk4 = RaceDisplayCheckPointEvent__vtable;
    arg0->unkC = 0;
}
