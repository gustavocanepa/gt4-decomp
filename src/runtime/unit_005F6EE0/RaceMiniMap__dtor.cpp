#include "gt4/RaceMiniMap.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMiniMap__vtable;

extern "C" void RaceMiniMap__dtor(struct RaceMiniMap *self, int deleteFlags) {
    self->unk14 = &RaceMiniMap__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
