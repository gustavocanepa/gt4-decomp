#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mRaceRecordUnit__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00430A10(s32 arg0);
extern "C" void mRaceRecordUnitHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRaceRecordUnit__refreshResult(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mRaceRecordUnit__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00430A10(p->unk10);
    mRaceRecordUnitHandle__destroy(&buf, 2);
}
