#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mCarGarage__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00147D50(s32 arg0);
extern "C" void mCarGarageHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MCarGarage__setupPartsBuffer(void) {
    struct Buf00109C40 buf;

    mCarGarage__initHandleFromCast(&buf);
    func_00147D50(buf.unk0);
    mCarGarageHandle__destroy(&buf, 2);
}
