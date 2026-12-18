#include "gt4/mStream.h"
typedef int s32;

extern void *mStream__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mStream__dtor(struct mStream *self, s32 deleteFlags) {
    self->unk4 = &mStream__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x28, 0x4, "RefCounter");
    }
}
