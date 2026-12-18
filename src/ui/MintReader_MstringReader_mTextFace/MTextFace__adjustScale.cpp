#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mTextFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002455C0(s32 arg0);
extern "C" void mTextFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MTextFace__adjustScale(void) {
    struct Buf00109C40 buf;

    mTextFace__initHandleFromCast(&buf);
    func_002455C0(buf.unk0);
    mTextFaceHandle__destroy(&buf, 2);
}
