#include "gt4/hStaticValue.h"
typedef int s32;

extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void hValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

/* Layout backed by include/gt4/hStaticValue.h and config/class_layout.json (size 0x10):
 *   0x00..0x0B: hValue base fields (0x04 vtable)
 *   0x0C: unkC (embedded object / static value)
 */
extern void *hStaticValue__vtable;

extern "C" void hStaticValue__dtor(void *arg0, s32 deleteFlags) {
    struct hStaticValue *self = (struct hStaticValue *)arg0;
    self->unk4 = &hStaticValue__vtable;
    RefHandle__destroy_00309378(&self->unkC, 2);
    hValue__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x10, 4, "RefCounter");
    }
}

