#include "types.h"
#include "gt4/mMBox.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char mMBox__vtable[];
s32 mBox__construct(void *);
void mMBox__construct(struct mMBox *arg0) {
    mBox__construct(arg0);
    arg0->unk4 = (s32)mMBox__vtable;
    arg0->unkC0 = 2;
    arg0->unkC4 = 0;
    arg0->unkC8 = 0;
}
