#include "gt4/mMBox.h"
typedef int s32;

extern void *mMBox__vtable;
extern "C" void mBox__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mMBox__dtor(struct mMBox *self, s32 deleteFlags) {
    self->unk4_pvoid = &mMBox__vtable;
    mBox__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0xcc, 0x4, "RefCounter");
    }
}
