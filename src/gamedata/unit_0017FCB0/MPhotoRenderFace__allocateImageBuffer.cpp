#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mPhotoRenderFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0019AEF0(s32 arg0);
extern "C" void mPhotoRenderFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MPhotoRenderFace__allocateImageBuffer(void) {
    struct Buf00109C40 buf;

    mPhotoRenderFace__initHandleFromCast(&buf);
    func_0019AEF0(buf.unk0);
    mPhotoRenderFaceHandle__destroy(&buf, 2);
}
