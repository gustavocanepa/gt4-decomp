#include "gt4/mScrollBox.h"
typedef int s32;

extern void *mScrollBox__vtable;
extern "C" void *mComposite__construct(void *);

extern "C" void *mScrollBox__construct(struct mScrollBox *arg0) {
    void *r0 = mComposite__construct(arg0);
    arg0->unkB0 = 0x0;
    arg0->unk4 = &mScrollBox__vtable;
    arg0->unkB4_pvoid = 0x0;
    arg0->unkB8_pvoid = 0x0;
    arg0->unkBC_pvoid = 0x0;
    return r0;
}
