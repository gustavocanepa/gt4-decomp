#include "types.h"

struct Obj {
    char pad[0x1118];
    s32 unk1118;
};

extern "C" void lookupPairValueOrZero(s32 arg0, s32 arg1);
extern char D_00846378[];

extern "C" void func_00437260(Obj *arg0) {
    lookupPairValueOrZero((s32)D_00846378, arg0->unk1118);
}
