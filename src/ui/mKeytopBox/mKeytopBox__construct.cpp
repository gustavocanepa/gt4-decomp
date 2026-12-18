#include "gt4/mKeytopBox.h"
extern "C" void *mComposite__construct(void *arg0);
extern "C" char mKeytopBox__vtable[];

extern "C" void mKeytopBox__construct(struct mKeytopBox *arg0)
{
    mComposite__construct(arg0);
    arg0->unkB0 = 0;
    arg0->unk4 = mKeytopBox__vtable;
}
