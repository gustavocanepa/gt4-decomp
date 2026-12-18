#include "gt4/hFunctionValue.h"
typedef int s32;

extern "C" void hValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hFunctionValue__vtable;

extern "C" void hFunctionValue__dtor(struct hFunctionValue *self, s32 deleteFlags) {
    self->unk4 = &hFunctionValue__vtable;
    hValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
