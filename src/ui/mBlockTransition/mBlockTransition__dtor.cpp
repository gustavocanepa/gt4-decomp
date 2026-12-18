#include "types.h"

extern "C" void func_0027AEB0(void *arg0);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mBlockTransition__vtable;
extern void *mTransition__vtable;

struct mBlockTransitionDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mBlockTransition__dtor(struct mBlockTransitionDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mBlockTransition__vtable;
    func_0027AEB0(self);
    self->unk4 = &mTransition__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x3C, 4, "RefCounter");
    }
}
