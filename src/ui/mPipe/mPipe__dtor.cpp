#include "gt4/mPipe.h"
typedef int s32;

extern "C" void func_005DA8D8(void *arg0, s32 arg1);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mPipe__vtable;

extern "C" void mPipe__dtor(void *self, s32 deleteFlags) {
    ((struct mPipe *)self)->unk4 = &mPipe__vtable;
    func_005DA8D8((char *)self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x150, 4, "RefCounter");
    }
}
