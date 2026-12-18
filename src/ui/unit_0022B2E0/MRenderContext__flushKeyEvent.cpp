#include "types.h"

struct Target {
    char pad[0x10];
    s32 id;
};

struct Handle {
    Target *p;
    s32 pad[3];
};

extern "C" Handle *mRenderContext__initHandleFromCast(Handle *);
extern "C" void mRenderContextHandle__destroy(Handle *, s32);
extern "C" s32 ui__readWordFromGlobal0x6197A0(void);
extern "C" void func_00250B98(s32, s32);

extern "C" void MRenderContext__flushKeyEvent(void) {
    Handle h;
    mRenderContext__initHandleFromCast(&h);
    s32 id = h.p->id;
    func_00250B98(id, ui__readWordFromGlobal0x6197A0());
    mRenderContextHandle__destroy(&h, 2);
}
