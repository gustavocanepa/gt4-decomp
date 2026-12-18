#include "gt4/mGameStats.h"
typedef int s32;

extern void *mGameStats__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mGameStats__dtor(struct mGameStats *self, s32 deleteFlags) {
    self->unk4_pvoid = &mGameStats__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x110, 0x4, "RefCounter");
    }
}
