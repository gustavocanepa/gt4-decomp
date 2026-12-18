#include "gt4/mImage.h"
typedef int s32;

extern "C" void mData__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mImage__vtable;

extern "C" void mImage__dtor(struct mImage *self, s32 deleteFlags) {
    self->unk4 = &mImage__vtable;
    mData__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
