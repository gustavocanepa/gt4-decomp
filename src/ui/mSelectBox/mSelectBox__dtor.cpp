/* Deleting destructor of mSelectBox (object size 0xFC, freed with the allocator name "RefCounter" when bit 0 of flags is set).
 * The vtable at +4 is reset, the heap buffer pointed to by +0xF0 is cleared and handed back to the heap free routine when it is non-null, the member at +0xF4 is destroyed (hFunctionObjectHandle__destroy, 2)
 * and the mScrollable base destructor runs with flag 0. Buffer contents and the owning array's meaning are not known. */
#include "gt4/mSelectBox.h"
typedef int s32;

extern "C" void free(void *self);
extern "C" void adhoc__deallocateAligned(void *self, s32 flags, s32 arg2, const char *arg3);
extern "C" void hFunctionObjectHandle__destroy(void *, s32);
extern "C" void mScrollable__dtor(void *, s32);

extern void *mSelectBox__vtable;

extern "C" void mSelectBox__dtor(void *self, s32 flags) {
    ((struct mSelectBox *)self)->unk4 = &mSelectBox__vtable;
    void *buffer = ((struct mSelectBox *)self)->unkF0;
    if (buffer != 0) {
        ((struct mSelectBox *)self)->unkF0 = 0;
        free(buffer);
    }
    hFunctionObjectHandle__destroy((char *)self + 0xF4, 2);
    mScrollable__dtor(self, 0);
    if (flags & 1) {
        return adhoc__deallocateAligned(self, 0xFC, 4, "RefCounter");
    }
}
