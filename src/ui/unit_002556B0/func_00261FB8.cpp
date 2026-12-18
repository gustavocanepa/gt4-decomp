#include "types.h"

extern "C" void MRectangleReader__initWordAt0x4AndPointerAt0x0(void *arg0);
extern "C" void func_0024DB78(void *arg0, s32 arg1);
extern "C" void MRectangleReader__dtor(void *arg0, s32 arg1);

extern "C" void func_00261FB8(s32 arg0) {
    char buf[8];
    MRectangleReader__initWordAt0x4AndPointerAt0x0(buf);
    func_0024DB78(buf, arg0);
    MRectangleReader__dtor(buf, 2);
}
