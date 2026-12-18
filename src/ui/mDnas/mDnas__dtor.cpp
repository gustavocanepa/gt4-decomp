#include "gt4/mDnas.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_0032EE90(void *);
extern "C" void hObject__dtor(void *, s32);

extern void *mDnas__vtable;

extern "C" void mDnas__dtor(void *self, s32 deleteFlags) {
    ((struct mDnas *)self)->unk4_pvoid = &mDnas__vtable;
    func_0032EE90((char *)self + 0x10);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x38, 4, "RefCounter");
    }
}
