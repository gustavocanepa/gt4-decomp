#include "gt4/mCallbackEvent.h"
typedef int s32;

extern void *mCallbackEvent__vtable;
extern "C" void mEvent__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mCallbackEvent__dtor(struct mCallbackEvent *self, s32 deleteFlags) {
    self->unk4 = &mCallbackEvent__vtable;
    mEvent__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x24, 0x4, "RefCounter");
    }
}
