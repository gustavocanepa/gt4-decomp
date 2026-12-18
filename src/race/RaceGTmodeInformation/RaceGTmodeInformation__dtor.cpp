#include "gt4/RaceGTmodeInformation.h"
typedef int s32;

extern void *RaceGTmodeInformation__vtable;
extern "C" void SPEC_DATABASE__CarEquipments__setVariationOrder(void *, s32);
extern "C" void RaceInformation__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceGTmodeInformation__dtor(struct RaceGTmodeInformation *self, s32 deleteFlags)
{
    self->unk12C_pvoid = &RaceGTmodeInformation__vtable;
    SPEC_DATABASE__CarEquipments__setVariationOrder(&self->unk130, 2);
    RaceInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
