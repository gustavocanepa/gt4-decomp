#include "gt4/hValue.h"
typedef int s32;

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hValue__vtable;

extern "C" void hValue__dtor(struct hValue *self, s32 deleteFlags) {
    self->unk4_pvoid = &hValue__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
