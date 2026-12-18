#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mDnas__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void ui__adjustArg0By0x10ToNoOp(s32 arg0);
extern "C" void mDnasHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MDnas__ShutDown(void) {
    struct Buf00109C40 buf;

    mDnas__initHandleFromCast(&buf);
    ui__adjustArg0By0x10ToNoOp(buf.unk0);
    mDnasHandle__destroy(&buf, 2);
}
