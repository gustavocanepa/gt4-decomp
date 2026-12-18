#include "gt4/mNetConf.h"
typedef int s32;

extern void *mNetConf__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mNetConf__dtor(struct mNetConf *self, s32 deleteFlags) {
    self->unk4 = &mNetConf__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x268, 0x4, "RefCounter");
    }
}
