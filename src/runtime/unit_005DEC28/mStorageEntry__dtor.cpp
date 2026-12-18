#include "gt4/mStorageEntry.h"
typedef int s32;

extern void *mStorageEntry__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mStorageEntry__dtor(struct mStorageEntry *self, s32 deleteFlags) {
    self->unk4 = &mStorageEntry__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xb8, 0x4, "RefCounter");
    }
}
