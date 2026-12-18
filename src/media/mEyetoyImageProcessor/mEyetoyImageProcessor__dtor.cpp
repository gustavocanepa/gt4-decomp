#include "gt4/mEyetoyImageProcessor.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mEyetoyImageProcessor__vtable;

extern "C" void mEyetoyImageProcessor__dtor(struct mEyetoyImageProcessor *self, s32 deleteFlags) {
    self->unk4 = &mEyetoyImageProcessor__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
