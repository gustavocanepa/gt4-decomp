#include "types.h"

extern void *mTransition__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

struct mCrossTransitionDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mCrossTransition__dtor(struct mCrossTransitionDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mTransition__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x40, 0x4, "RefCounter");
    }
}
