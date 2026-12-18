#include "types.h"

extern void *mColorTransition__vtable;
extern void *mTransition__vtable;
extern "C" void func_00203118(void *, s32);
extern "C" void hObject__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

struct mColorTransitionDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mColorTransition__dtor(void *self, s32 deleteFlags) {
    ((struct mColorTransitionDtorLayout *)self)->unk4 = &mColorTransition__vtable;
    func_00203118((char *)self + 0x28, 0x2);
    ((struct mColorTransitionDtorLayout *)self)->unk4 = &mTransition__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x38, 0x4, "RefCounter");
    }
}
