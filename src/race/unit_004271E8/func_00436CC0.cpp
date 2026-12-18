#include "types.h"

struct Obj {
    char pad[0x10B0];
    s32 unk10B0;
};

extern char D_00846358[];

extern "C" void lookupPairValueOrZero(void *arg0, s32 arg1);

extern "C" void func_00436CC0(struct Obj *arg0) {
    lookupPairValueOrZero(D_00846358, arg0->unk10B0);
}
