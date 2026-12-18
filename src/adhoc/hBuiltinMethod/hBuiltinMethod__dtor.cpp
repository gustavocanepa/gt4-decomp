#include "gt4/hBuiltinMethod.h"
typedef int s32;

extern "C" void hMethodValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hBuiltinMethod__vtable;

extern "C" void hBuiltinMethod__dtor(struct hBuiltinMethod *self, s32 deleteFlags) {
    self->unk4 = &hBuiltinMethod__vtable;
    hMethodValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
