#include "types.h"

extern "C" void RefCounter__releaseWeak(s32 arg0);
extern "C" void stl__vector__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *hInst__vtable;
extern void *mClassDefine__vtable;

/* Layout backed by config/class_layout.json (size 0x20) and config/class_fields.json:
 *   0x04: vptr
 *   0x0C: class name / symbol handle object (dtor stl__vector__dtor)
 *   0x1C: unk1C (released via RefCounter__releaseWeak)
 */
struct mClassDefineLayout {
    void *ref_count;
    void *vtable;
    s32 unk8;
    char class_handle[0x10];   /* 0x0C..0x1B */
    s32 unk1C;                 /* 0x1C */
};

extern "C" void mClassDefine__dtor(mClassDefineLayout *self, s32 deleteFlags) {
    self->vtable = &mClassDefine__vtable;
    s32 p = self->unk1C;
    if (p != 0) {
        RefCounter__releaseWeak(p);
    }
    stl__vector__dtor(self->class_handle, 2);
    self->vtable = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x20, 4, "RefCounter");
    }
}
