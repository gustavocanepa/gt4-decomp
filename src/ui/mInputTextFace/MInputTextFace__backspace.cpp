#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mInputTextFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002A7AA0(s32 arg0);
extern "C" void mInputTextFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MInputTextFace__backspace(void) {
    struct Buf00109C40 buf;

    mInputTextFace__initHandleFromCast(&buf);
    func_002A7AA0(buf.unk0);
    mInputTextFaceHandle__destroy(&buf, 2);
}
