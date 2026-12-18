#include "gt4/mFavorite.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mFavorite__vtable;

extern "C" void mFavorite__dtor(struct mFavorite *self, s32 deleteFlags) {
    self->unk4 = &mFavorite__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x14, 4, "RefCounter");
    }
}
