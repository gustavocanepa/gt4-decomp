#include "types.h"

struct Handle { s32 p; s32 pad[3]; };
extern s32 D_00618EF0;
extern "C" void hInt__initHandleFromCast(Handle *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(Handle *, s32);

extern "C" void MMovieFace__expandAlpha(void *self, s32 n, s32 x) {
    if (n > 0) {
        Handle h;
        hInt__initHandleFromCast(&h, x);
        s32 r = adhoc__readWordAt0x10_002FE250(h.p);
        D_00618EF0 = r != 0;
        HInt__dtor(&h, 2);
    }
}
