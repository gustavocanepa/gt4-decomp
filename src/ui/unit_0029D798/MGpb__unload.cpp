#include "types.h"

struct Buf0029D998 {
    void *unk0;
    char pad[0xC];
};

extern "C" void mGpb__initHandleFromCast(struct Buf0029D998 *arg0);
extern "C" void ui__adjustArg0By0x10_0029DEF8(s32 arg0);
extern "C" void mGpbHandle__destroy(struct Buf0029D998 *arg0, int arg1);

extern "C" void MGpb__unload(s32 arg0, s32 arg1, s32 arg2) {
    struct Buf0029D998 buf;

    if (arg2 > 0) {
        mGpb__initHandleFromCast(&buf);
        ui__adjustArg0By0x10_0029DEF8((s32)buf.unk0);
        mGpbHandle__destroy(&buf, 2);
    }
}
