#include "types.h"

extern void *HFrame__vtable;
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void HCodeFrame__dtor(void *self, s32 deleteFlags) {
    *(void **)(self) = &HFrame__vtable;
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x14, 0x4, "HFrame");
    }
}
