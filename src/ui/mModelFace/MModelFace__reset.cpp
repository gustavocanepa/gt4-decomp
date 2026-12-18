#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mModelFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002BCB00(s32 arg0);
extern "C" void mModelFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MModelFace__reset(void) {
    struct Buf00109C40 buf;

    mModelFace__initHandleFromCast(&buf);
    func_002BCB00(buf.unk0);
    mModelFaceHandle__destroy(&buf, 2);
}
