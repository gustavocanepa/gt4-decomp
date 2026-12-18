#include "gt4/mGameInputData.h"
typedef int s32;

extern void *mGameInputData__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mGameInputData__dtor(struct mGameInputData *self, s32 deleteFlags) {
    self->unk4_pvoid = &mGameInputData__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0xc4, 0x4, "RefCounter");
    }
}
