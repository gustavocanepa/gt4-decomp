#include "gt4/hAttribute.h"
typedef int s32;

extern "C" void hValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hAttribute__vtable;

extern "C" void hAttribute__dtor(struct hAttribute *self, s32 deleteFlags) {
    self->unk4_pvoid = &hAttribute__vtable;
    hValue__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
