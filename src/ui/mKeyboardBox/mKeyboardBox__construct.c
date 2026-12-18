#include "types.h"
#include "gt4/mKeyboardBox.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char mKeyboardBox__vtable[];
s32 mComposite__construct(void *);
void mInputTextFaceHandle__initRetained(void *, s32 *);
void mKeyboardBox__construct(void *arg0) {
    s32 sp[4];
    mComposite__construct(arg0);
    ((struct mKeyboardBox *)arg0)->unk4 = (s32)mKeyboardBox__vtable;
    sp[0] = 0;
    mInputTextFaceHandle__initRetained((s8 *)arg0 + 0xB0, sp);
}
