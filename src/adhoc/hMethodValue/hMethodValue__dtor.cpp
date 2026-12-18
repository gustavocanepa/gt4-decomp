#include "gt4/hMethodValue.h"
typedef int s32;

extern "C" void hValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hMethodValue__vtable;

extern "C" void hMethodValue__dtor(struct hMethodValue *self, s32 deleteFlags) {
    self->unk4 = &hMethodValue__vtable;
    hValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
