#include "gt4/hBuiltinFunction.h"
typedef int s32;

extern "C" void hFunctionValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hBuiltinFunction__vtable;

extern "C" void hBuiltinFunction__dtor(struct hBuiltinFunction *self, s32 deleteFlags) {
    self->unk4 = &hBuiltinFunction__vtable;
    hFunctionValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
