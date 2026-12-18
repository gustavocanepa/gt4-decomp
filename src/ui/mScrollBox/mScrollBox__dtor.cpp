#include "gt4/mScrollBox.h"
typedef int s32;

extern "C" void mComposite__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mScrollBox__vtable;

extern "C" void mScrollBox__dtor(struct mScrollBox *self, s32 deleteFlags) {
    self->unk4 = &mScrollBox__vtable;
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC0, 4, "RefCounter");
    }
}
