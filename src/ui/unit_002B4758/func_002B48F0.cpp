#include "types.h"
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void mWidget__getWindowSize(void *, s32 *, s32 *);
extern "C" void *ui__readWordAt0xBC(void *);
extern "C" void func_002B50F8(void *, void *, s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void func_0030BA08(void *, s32);

struct W {
    char pad[0xC0];
    s32 unkC0;
    s32 unkC4;
};

extern "C" void func_002B48F0(W *arg0, void *arg1, s32 arg2) {
    s32 sp0[8];
    s32 sp20[4];
    if (arg2 != 0) {
        func_0030BA08(sp20, arg2);
        mWidget__initHandleFromCast(sp0, sp20);
        RefHandle__destroy_00309378(sp20, 2);
        func_002B50F8(arg0, arg1, sp0[0]);
        mWidget__getWindowSize(ui__readWordAt0xBC(arg0), &arg0->unkC0, &arg0->unkC4);
        mWidgetHandle__destroy(sp0, 2);
        return;
    }
    func_002B50F8(arg0, arg1, arg2);
}
