#include "types.h"

/* Layout backed by config/class_layout.json (mUndef size 0x18):
 *   0x00: ref_count
 *   0x04: vtable (mUndef)
 *   0x08: sym_id / path at 0x08
 */
struct mUndefLayout {
    void *ref_count;
    void *vtable;
    char path[0x10];
};

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void stl__vector__dtor(void *arg0, s32 arg1);

extern void *hInst__vtable;
extern void *mUndef__vtable;

extern "C" void mUndef__dtor(void *arg0, s32 deleteFlags) {
    mUndefLayout *self = (mUndefLayout *)arg0;
    self->vtable = &mUndef__vtable;
    stl__vector__dtor(self->path, 2);
    self->vtable = &hInst__vtable;
    RefCounter__dtor(arg0, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(arg0, 0x18, 4, "RefCounter");
    }
}
