#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mManager__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00219A88(s32 arg0);
extern "C" void mManagerHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MManager__finishProject(void) {
    struct Buf00109C40 buf;

    mManager__initHandleFromCast(&buf);
    func_00219A88(buf.unk0);
    mManagerHandle__destroy(&buf, 2);
}
