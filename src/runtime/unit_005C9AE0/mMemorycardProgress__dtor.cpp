#include "gt4/mMemorycardProgress.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mMemorycardProgress__vtable;

extern "C" void mMemorycardProgress__dtor(struct mMemorycardProgress *self, s32 deleteFlags) {
    self->unk4 = &mMemorycardProgress__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
