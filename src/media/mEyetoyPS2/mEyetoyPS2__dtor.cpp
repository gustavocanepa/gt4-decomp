#include "gt4/mEyetoyPS2.h"
typedef int s32;

extern void *mEyetoyPS2__vtable;
extern "C" void mEyetoyPS2__virtual_50(void *);
extern "C" void mEyetoy__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mEyetoyPS2__dtor(struct mEyetoyPS2 *self, s32 deleteFlags) {
    self->unk4 = &mEyetoyPS2__vtable;
    mEyetoyPS2__virtual_50(self);
    mEyetoy__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x20, 0x4, "RefCounter");
    }
}
