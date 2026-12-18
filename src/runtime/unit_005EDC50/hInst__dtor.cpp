#include "gt4/hInst.h"
typedef int s32;

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hInst__vtable;

extern "C" void hInst__dtor(struct hInst *self, s32 deleteFlags) {
    self->unk4 = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
