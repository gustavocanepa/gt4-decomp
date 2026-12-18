#include "gt4/hMethodObject.h"
typedef int s32;

/* Layout backed by include/gt4/hMethodObject.h (size 0x18):
 *   0x00..0x0F: base fields (0x04 vtable)
 *   0x10: target object (size 4)
 *   0x14: method pointer (size 4)
 */
struct hMethodObjectLayout {
    void *ref_count;
    void *vtable;
    s32 base_fields[2];
    void *target;
    void *method;
};

extern "C" void RefHandle__destroy_003038E0(void *arg0, s32 arg1);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hMethodObject__vtable;

extern "C" void hMethodObject__dtor(void *arg0, s32 deleteFlags) {
    hMethodObjectLayout *self = (hMethodObjectLayout *)arg0;
    self->vtable = &hMethodObject__vtable;
    RefHandle__destroy_003038E0(&self->method, 2);
    RefHandle__destroy_00309378(&self->target, 2);
    hObject__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x18, 4, "RefCounter");
    }
}
