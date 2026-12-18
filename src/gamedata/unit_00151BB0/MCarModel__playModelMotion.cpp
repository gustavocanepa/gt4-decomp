#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mCarModel__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00153E20(s32 arg0);
extern "C" void mCarModelHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MCarModel__playModelMotion(void) {
    struct Buf00109C40 buf;

    mCarModel__initHandleFromCast(&buf);
    func_00153E20(buf.unk0);
    mCarModelHandle__destroy(&buf, 2);
}
