#include "gt4/mPlayerStats.h"
typedef int s32;

extern void *mPlayerStats__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mPlayerStats__dtor(struct mPlayerStats *self, s32 deleteFlags) {
    self->unk4 = &mPlayerStats__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x110, 0x4, "RefCounter");
    }
}
