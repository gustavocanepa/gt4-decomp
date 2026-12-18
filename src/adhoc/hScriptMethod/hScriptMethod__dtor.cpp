#include "gt4/hScriptMethod.h"
typedef int s32;

/* Layout backed by include/gt4/hScriptMethod.h and config/class_layout.json (size 0x10):
 *   0x00..0x0B: hMethodValue base fields (0x04 vtable)
 *   0x0C: unkC (method code reference)
 */
struct hScriptMethodLayout {
    void *ref_count;
    void *vtable;
    s32 base_field;
    void *unkC;
};

extern "C" void hCodeHandle__destroy(void *arg0, s32 arg1);
extern "C" void hMethodValue__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hScriptMethod__vtable;

extern "C" void hScriptMethod__dtor(void *arg0, s32 deleteFlags) {
    hScriptMethodLayout *self = (hScriptMethodLayout *)arg0;
    self->vtable = &hScriptMethod__vtable;
    hCodeHandle__destroy(&self->unkC, 2);
    hMethodValue__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x10, 4, "RefCounter");
    }
}
