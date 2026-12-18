#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mComm__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00271E40(s32 arg0);
extern "C" void mCommHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MComm__close(void) {
    struct Buf00109C40 buf;

    mComm__initHandleFromCast(&buf);
    func_00271E40(buf.unk0);
    mCommHandle__destroy(&buf, 2);
}
