#include "gt4/mFBox.h"
typedef int s32;

extern "C" void mBox__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mFBox__vtable;

extern "C" void mFBox__dtor(struct mFBox *self, s32 deleteFlags) {
    self->unk4 = &mFBox__vtable;
    mBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC0, 4, "RefCounter");
    }
}
