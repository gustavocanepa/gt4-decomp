#include "types.h"

struct Buf {
    void *ptr;
    char pad[0xC];
};

extern "C" void mDnas__initHandleFromCast(struct Buf *arg0);
extern "C" void func_0032EE88(void *arg0);
extern "C" void mDnasHandle__destroy(struct Buf *arg0, s32 arg1);

extern "C" void MDnas__Abort(void) {
    struct Buf buf;

    mDnas__initHandleFromCast(&buf);
    func_0032EE88((char *)buf.ptr + 0x10);
    mDnasHandle__destroy(&buf, 2);
}
