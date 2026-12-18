#include "gt4/RaceNetRallyBattleInformation.h"
extern "C" void *RaceNetSinglePlayerInformation__construct(void);
extern "C" char RaceNetRallyBattleInformation__vtable[];

extern "C" void RaceNetRallyBattleInformation__construct(struct RaceNetRallyBattleInformation *arg0)
{
    RaceNetSinglePlayerInformation__construct();
    arg0->unk12C = RaceNetRallyBattleInformation__vtable;
}
