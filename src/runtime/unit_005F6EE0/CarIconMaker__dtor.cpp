#include "gt4/CarIconMaker.h"
extern "C" void startup__destroyAndDeleteIfOwned_00101078(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *CarIconMaker__vtable;

extern "C" void CarIconMaker__dtor(struct CarIconMaker *self, int deleteFlags) {
    self->unk64 = &CarIconMaker__vtable;
    startup__destroyAndDeleteIfOwned_00101078(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
