#include "gt4/mMovie.h"
typedef int s32;

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mMovie__vtable;

extern "C" void mMovie__dtor(struct mMovie *self, s32 deleteFlags) {
    self->unk4 = &mMovie__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
