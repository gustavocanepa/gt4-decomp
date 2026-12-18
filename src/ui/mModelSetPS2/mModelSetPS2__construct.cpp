#include "gt4/mModelSetPS2.h"
extern "C" void *mModelSet__construct(void *arg0);
extern "C" char mModelSetPS2__vtable[];

extern "C" void mModelSetPS2__construct(struct mModelSetPS2 *arg0)
{
    mModelSet__construct(arg0);
    arg0->unkC = 0;
    arg0->unk8 = 0;
    arg0->unk4 = mModelSetPS2__vtable;
}
