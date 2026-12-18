#include "gt4/RaceTexturePanel.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceTexturePanel__vtable;

extern "C" void RaceTexturePanel__dtor(struct RaceTexturePanel *self, int deleteFlags) {
    self->unk14 = &RaceTexturePanel__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
