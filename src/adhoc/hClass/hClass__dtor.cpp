#include "gt4/hClass.h"
typedef int s32;

extern void *hClass__vtable;
extern "C" void hModule__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void hClass__dtor(struct hClass *self, s32 deleteFlags) {
    self->unk4 = &hClass__vtable;
    hModule__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x38, 0x4, "RefCounter");
    }
}
