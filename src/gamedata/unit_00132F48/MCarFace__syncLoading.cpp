#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mCarFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0013A470(s32 arg0);
extern "C" void mCarFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MCarFace__syncLoading(void) {
    struct Buf00109C40 buf;

    mCarFace__initHandleFromCast(&buf);
    func_0013A470(buf.unk0);
    mCarFaceHandle__destroy(&buf, 2);
}
