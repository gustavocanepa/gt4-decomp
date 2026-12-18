#include "gt4/mGameStats.h"
typedef int s32;

extern void *mGameStats__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mGameStats__dtor(struct mGameStats *self, s32 deleteFlags) {
    self->unk4_pvoid = &mGameStats__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x110, 0x4, "RefCounter");
    }
}
