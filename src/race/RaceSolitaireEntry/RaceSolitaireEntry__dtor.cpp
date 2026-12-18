#include "gt4/RaceSolitaireEntry.h"
extern "C" void race__destroyAndDeleteIfOwned_0033B840(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSolitaireEntry__vtable;

extern "C" void RaceSolitaireEntry__dtor(struct RaceSolitaireEntry *self, int deleteFlags) {
    self->unk20 = &RaceSolitaireEntry__vtable;
    race__destroyAndDeleteIfOwned_0033B840(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
