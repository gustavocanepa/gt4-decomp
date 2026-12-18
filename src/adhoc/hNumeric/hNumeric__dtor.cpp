#include "gt4/hNumeric.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hNumeric__vtable;

extern "C" void hNumeric__dtor(struct hNumeric *self, s32 deleteFlags) {
    self->unk4 = &hNumeric__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
