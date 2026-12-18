#include "gt4/mFlash.h"
extern "C" void *mData__construct(void *arg0);
extern "C" char mFlash__vtable[];

extern "C" void mFlash__construct(struct mFlash *arg0)
{
    mData__construct(arg0);
    arg0->unk8 = 0;
    arg0->unk4 = mFlash__vtable;
}
