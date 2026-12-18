#include "gt4/mSelectBar.h"
typedef int s32;

extern "C" void free(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void mScrollable__dtor(void *, s32);

extern void *mSelectBar__vtable;

extern "C" void mSelectBar__dtor(struct mSelectBar *self, s32 deleteFlags) {
    self->unk4 = &mSelectBar__vtable;
    void *p = self->unkF0;
    if (p != 0) {
        self->unkF0 = 0;
        free(p);
    }
    mScrollable__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xF8, 4, "RefCounter");
    }
}
