#include "gt4/hLocalVariable.h"
typedef int s32;

extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void hVariable__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

/* Layout backed by include/gt4/hLocalVariable.h and config/class_layout.json (size 0x18):
 *   0x00..0x13: hVariable base fields (0x04 vtable)
 *   0x14: unk14 (local variable target reference/value)
 */
extern void *hLocalVariable__vtable;

extern "C" void hLocalVariable__dtor(void *arg0, s32 deleteFlags) {
    struct hLocalVariable *self = (struct hLocalVariable *)arg0;
    self->unk4_pvoid = &hLocalVariable__vtable;
    RefHandle__destroy_00309378(&self->unk14, 2);
    hVariable__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x18, 4, "RefCounter");
    }
}

