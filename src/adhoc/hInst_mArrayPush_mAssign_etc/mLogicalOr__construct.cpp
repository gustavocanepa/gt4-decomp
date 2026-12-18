#include "gt4/mLogicalOr.h"
typedef int s32;

extern void *mLogicalOr__vtable;
extern "C" void *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(void *);

extern "C" void *mLogicalOr__construct(struct mLogicalOr *arg0, s32 arg1) {
    void *r0 = RefCounter__initWordAt0x0AndPointerAt0x4_00328420(arg0);
    arg0->unk4 = &mLogicalOr__vtable;
    arg0->unk8_pvoid = (void *)(arg1);
    return r0;
}
