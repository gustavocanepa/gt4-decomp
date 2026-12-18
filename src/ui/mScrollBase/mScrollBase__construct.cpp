#include "gt4/mScrollBase.h"
extern "C" void *mComposite__construct(void *arg0);
extern "C" char mScrollBase__vtable[];

extern "C" void mScrollBase__construct(struct mScrollBase *arg0)
{
    mComposite__construct(arg0);
    arg0->unkB0 = 0;
    arg0->unk4 = mScrollBase__vtable;
}
