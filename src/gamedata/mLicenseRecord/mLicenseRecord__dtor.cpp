#include "gt4/mLicenseRecord.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mLicenseRecord__vtable;

extern "C" void mLicenseRecord__dtor(struct mLicenseRecord *self, s32 deleteFlags) {
    self->unk4 = &mLicenseRecord__vtable;
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x14, 4, "RefCounter");
    }
}
