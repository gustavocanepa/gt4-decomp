#include "gt4/mModelSet.h"
typedef int s32;

extern "C" void mData__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mModelSet__vtable;

extern "C" void mModelSet__dtor(struct mModelSet *self, s32 deleteFlags) {
    self->unk4 = &mModelSet__vtable;
    mData__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
