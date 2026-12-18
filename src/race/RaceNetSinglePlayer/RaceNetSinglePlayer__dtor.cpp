#include "gt4/RaceNetSinglePlayer.h"
extern "C" void RaceSinglePlayer__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceNetSinglePlayer__vtable;

extern "C" void RaceNetSinglePlayer__dtor(struct RaceNetSinglePlayer *self, int deleteFlags) {
    self->unk64 = &RaceNetSinglePlayer__vtable;
    RaceSinglePlayer__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
