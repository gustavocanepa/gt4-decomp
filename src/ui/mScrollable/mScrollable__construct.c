#include "types.h"
#include "gt4/mScrollable.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char mScrollable__vtable[];
s32 mComposite__construct(void *);
void mScrollable__construct(struct mScrollable *arg0) {
    mComposite__construct(arg0);
    arg0->unk4 = (s32)mScrollable__vtable;
    arg0->unkB0 = 0;
    arg0->unkB4 = 0;
    arg0->unkB8 = 0;
}
