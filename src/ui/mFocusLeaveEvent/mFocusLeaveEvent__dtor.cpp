#include "types.h"

extern "C" void mEvent__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mCrossingEvent__vtable;

struct mFocusLeaveEventDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mFocusLeaveEvent__dtor(struct mFocusLeaveEventDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mCrossingEvent__vtable;
    mEvent__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
