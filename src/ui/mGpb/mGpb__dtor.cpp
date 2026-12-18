#include "gt4/mGpb.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_0048F448(void *);
extern "C" void engine__destroyAndDeleteIfOwned_0048F2B0(void *, s32);
extern "C" void hObject__dtor(void *, s32);

extern void *mGpb__vtable;

extern "C" void mGpb__dtor(void *self, s32 deleteFlags) {
    ((struct mGpb *)self)->unk4 = &mGpb__vtable;
    func_0048F448((char *)self + 0x10);
    engine__destroyAndDeleteIfOwned_0048F2B0((char *)self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x18, 4, "RefCounter");
    }
}
