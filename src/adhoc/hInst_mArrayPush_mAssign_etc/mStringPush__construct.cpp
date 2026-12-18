#include "gt4/mStringPush.h"
typedef int s32;

extern void *mStringPush__vtable;
extern "C" void *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(void *);

extern "C" void *mStringPush__construct(struct mStringPush *arg0, s32 arg1) {
    void *r0 = RefCounter__initWordAt0x0AndPointerAt0x4_00328420(arg0);
    arg0->unk4 = &mStringPush__vtable;
    arg0->unk8 = (void *)(arg1);
    return r0;
}
