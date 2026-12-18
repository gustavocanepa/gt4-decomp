#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mMovieFace__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0021FE08(s32 arg0);
extern "C" void mMovieFaceHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMovieFace__unload(void) {
    struct Buf00109C40 buf;

    mMovieFace__initHandleFromCast(&buf);
    func_0021FE08(buf.unk0);
    mMovieFaceHandle__destroy(&buf, 2);
}
