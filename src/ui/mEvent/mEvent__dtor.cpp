#include "gt4/mEvent.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void RefCounter__releaseWeak(void *);
extern "C" void hObject__dtor(void *, s32);

extern void *mEvent__vtable;

extern "C" void mEvent__dtor(struct mEvent *self, s32 deleteFlags) {
    self->unk4 = &mEvent__vtable;
    void *p = self->unk1C;
    if (p != 0) {
        RefCounter__releaseWeak(p);
    }
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
