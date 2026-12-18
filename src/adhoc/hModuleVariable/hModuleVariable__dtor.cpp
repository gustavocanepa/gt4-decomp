#include "gt4/hModuleVariable.h"
typedef int s32;

/* Layout backed by include/gt4/hModuleVariable.h (size 0x1C):
 *   0x00..0x13: base fields (0x04 vtable)
 *   0x14: target (size 4)
 *   0x18: module handle (size 4)
 */
struct hModuleVariableLayout {
    void *ref_count;
    void *vtable;
    s32 base_fields[3];
    void *target;
    void *module;
};

extern "C" void RefHandle__destroy_00323B60(void *arg0, s32 arg1);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void hVariable__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hModuleVariable__vtable;

extern "C" void hModuleVariable__dtor(void *arg0, s32 deleteFlags) {
    hModuleVariableLayout *self = (hModuleVariableLayout *)arg0;
    self->vtable = &hModuleVariable__vtable;
    RefHandle__destroy_00323B60(&self->module, 2);
    RefHandle__destroy_00309378(&self->target, 2);
    hVariable__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x1C, 4, "RefCounter");
    }
}
