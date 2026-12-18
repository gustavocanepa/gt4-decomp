#include "gt4/mGTShirt.h"
typedef int s32;

extern "C" void mEyetoyImageProcessor__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mGTShirt__vtable;

extern "C" void mGTShirt__dtor(struct mGTShirt *self, s32 deleteFlags) {
    self->unk4 = &mGTShirt__vtable;
    mEyetoyImageProcessor__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
