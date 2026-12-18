#include "types.h"
struct Obj { s32 v; };
extern "C" char D_00845E90[];
extern "C" char D_00845E98[];
extern "C" char D_006A55C8[];
extern "C" char D_006A56A8[];
extern "C" void libstream__writeWordPairAt0x4And0x0_0057B198(Obj *arg0, s32 arg1, s32 arg2);

extern "C" void unitStatics_00431CE8__dispatch(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize == 1)
        libstream__writeWordPairAt0x4And0x0_0057B198((Obj *)D_00845E90, (s32)D_006A55C8, 0x10);
    if (priority == 0xFFFF && initialize == 1)
        libstream__writeWordPairAt0x4And0x0_0057B198((Obj *)D_00845E98, (s32)D_006A56A8, 0xF);
}
