#include "types.h"

extern void *HFrame__vtable;
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void HFrame__dtor(void *self, s32 deleteFlags) {
    *(void **)(self) = &HFrame__vtable;
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x4, 0x4, "HFrame");
    }
}
