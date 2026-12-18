#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mHttp__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_001D9C58(s32 arg0);
extern "C" void mHttpHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MHttp__abort(void) {
    struct Buf00109C40 buf;

    mHttp__initHandleFromCast(&buf);
    func_001D9C58(buf.unk0);
    mHttpHandle__destroy(&buf, 2);
}
