#include "types.h"
#include "gt4/mButton.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char mButton__vtable[];
s32 mComposite__construct(void *);
void func_00265F10(void *, s32);
void hFunctionObjectHandle__initRetained(void *, s32 *);
void mButton__construct(void *arg0) {
    s32 sp[4];
    mComposite__construct(arg0);
    ((struct mButton *)arg0)->unk4 = (s32)mButton__vtable;
    sp[0] = 0;
    hFunctionObjectHandle__initRetained((s8 *)arg0 + 0xB0, sp);
    func_00265F10(arg0, 1);
}
