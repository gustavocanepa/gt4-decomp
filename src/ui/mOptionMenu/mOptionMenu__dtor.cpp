#include "gt4/mOptionMenu.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mFBox__dtor(void *, s32);

extern void *mOptionMenu__vtable;

struct mOptionMenuInternal {
    void *vptr0;
    void *unk4;
    char pad8[0xC4];
    void *pCC[3];
};

extern "C" void mOptionMenu__dtor(mOptionMenuInternal *self, s32 deleteFlags) {
    self->unk4 = &mOptionMenu__vtable;
    hFunctionObjectHandle__destroy(&self->pCC[2], 2);
    hFunctionObjectHandle__destroy(&self->pCC[1], 2);
    hFunctionObjectHandle__destroy(&self->pCC[0], 2);
    mFBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x120, 4, "RefCounter");
    }
}
