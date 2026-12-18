#include "gt4/mProject.h"
typedef int s32;

extern "C" void func_00485C50(void *arg0, s32 arg1);
extern "C" void mComposite__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mProject__vtable;

extern "C" void mProject__dtor(void *self, s32 deleteFlags) {
    ((struct mProject *)self)->unk4_pvoid = &mProject__vtable;
    func_00485C50((char *)self + 0xB0, 2);
    mComposite__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xB8, 4, "RefCounter");
    }
}
