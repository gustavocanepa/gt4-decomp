#include "types.h"
#include "gt4/mBox.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 mComposite__construct();                            /* extern */
s32 ui__writeWordAt0xAC(void *, s32);             /* extern */

extern char mBox__vtable[];
void mBox__construct(struct mBox *arg0) {
    mComposite__construct();
    arg0->unkB0 = 0;
    arg0->unkB4 = 0;
    arg0->unk4 = (s32)mBox__vtable;
    arg0->unkB8 = 0;
    arg0->unkBC = 0;
    ui__writeWordAt0xAC(arg0, 1);
}
