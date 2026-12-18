#include "gt4/mOptionMenu.h"
typedef int s32;

extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_002F9B38(void *, s32);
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
    func_002F9B38(&self->pCC[2], 2);
    func_002F9B38(&self->pCC[1], 2);
    func_002F9B38(&self->pCC[0], 2);
    mFBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x120, 4, "RefCounter");
    }
}
