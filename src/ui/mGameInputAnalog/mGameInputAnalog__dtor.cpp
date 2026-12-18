#include "gt4/mGameInputAnalog.h"
typedef int s32;

extern void *mGameInputAnalog__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mGameInputAnalog__dtor(struct mGameInputAnalog *self, s32 deleteFlags) {
    self->unk4_pvoid = &mGameInputAnalog__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x54, 0x4, "RefCounter");
    }
}
