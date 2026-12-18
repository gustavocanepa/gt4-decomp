#include "types.h"
#include "gt4/mProject.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 mComposite__construct();                            /* extern */
s32 engine__clearWordPairAt0x4And0x0_00485C40(s32);                         /* extern */

extern char mProject__vtable[];
void mProject__construct(void *arg0) {
    mComposite__construct();
    ((struct mProject *)arg0)->unk4 = (s32)mProject__vtable;
    engine__clearWordPairAt0x4And0x0_00485C40(arg0 + 0xB0);
}
