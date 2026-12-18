#include "gt4/RaceSolitaireInformation.h"
typedef int s32;

extern void *RaceSolitaireInformation__vtable;
extern "C" void func_003D62A8(void *, s32);
extern "C" void RaceInformation__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceSolitaireInformation__dtor(struct RaceSolitaireInformation *self, s32 deleteFlags)
{
    self->unk12C = &RaceSolitaireInformation__vtable;
    func_003D62A8(&self->unk130, 2);
    RaceInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
