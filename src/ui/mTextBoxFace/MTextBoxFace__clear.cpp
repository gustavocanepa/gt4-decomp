#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mTextBoxFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002E54F0(s32 arg0);
extern "C" void mTextBoxFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MTextBoxFace__clear(void) {
    struct Buf00109C40 buf;

    mTextBoxFace__initHandleFromCast(&buf);
    func_002E54F0(buf.unk0);
    mTextBoxFaceHandle__destroy(&buf, 2);
}
