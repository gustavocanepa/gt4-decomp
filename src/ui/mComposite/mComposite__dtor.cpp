#include "gt4/mComposite.h"
typedef int s32;

extern void *mComposite__vtable;
extern "C" void mWidget__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mComposite__dtor(struct mComposite *self, s32 deleteFlags) {
    self->unk4 = &mComposite__vtable;
    mWidget__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xb0, 0x4, "RefCounter");
    }
}
