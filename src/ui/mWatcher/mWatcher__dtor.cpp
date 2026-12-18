#include "gt4/mWatcher.h"
typedef int s32;

extern void *mWatcher__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mWatcher__dtor(struct mWatcher *self, s32 deleteFlags) {
    self->unk4_pvoid = &mWatcher__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x1c, 0x4, "RefCounter");
    }
}
