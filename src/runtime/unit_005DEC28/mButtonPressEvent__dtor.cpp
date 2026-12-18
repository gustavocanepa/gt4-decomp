#include "types.h"

extern "C" void mWindowEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mButtonEvent__vtable;

struct mButtonPressEventDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mButtonPressEvent__dtor(struct mButtonPressEventDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mButtonEvent__vtable;
    mWindowEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x30, 4, "RefCounter");
    }
}
