#include "gt4/RaceMTRSpeedMeterPanel.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMTRSpeedMeterPanel__vtable;

extern "C" void RaceMTRSpeedMeterPanel__dtor(struct RaceMTRSpeedMeterPanel *self, int deleteFlags) {
    self->unk14_pvoid = &RaceMTRSpeedMeterPanel__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
