#include "gt4/hBuiltinStatic.h"
typedef int s32;

extern "C" void hValue__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hBuiltinStatic__vtable;

extern "C" void hBuiltinStatic__dtor(struct hBuiltinStatic *self, s32 deleteFlags) {
    self->unk4_pvoid = &hBuiltinStatic__vtable;
    hValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x14, 4, "RefCounter");
    }
}
