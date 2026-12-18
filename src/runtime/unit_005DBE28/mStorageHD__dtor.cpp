#include "types.h"

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mStorage__vtable;

struct mStorageHDDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mStorageHD__dtor(struct mStorageHDDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mStorage__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x14, 4, "RefCounter");
    }
}
