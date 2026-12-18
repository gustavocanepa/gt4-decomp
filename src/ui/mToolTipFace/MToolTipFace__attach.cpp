#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mToolTipFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00249FB8(s32 arg0);
extern "C" void mToolTipFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MToolTipFace__attach(void) {
    struct Buf00109C40 buf;

    mToolTipFace__initHandleFromCast(&buf);
    func_00249FB8(buf.unk0);
    mToolTipFaceHandle__destroy(&buf, 2);
}
