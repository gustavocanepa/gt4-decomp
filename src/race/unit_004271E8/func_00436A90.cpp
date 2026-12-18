#include "types.h"

struct Obj {
    char pad[0x10F4];
    s32 unk10F4;
};

extern char D_00846348[];

extern "C" void lookupPairValueOrZero(void *arg0, s32 arg1);

extern "C" void func_00436A90(struct Obj *arg0) {
    lookupPairValueOrZero(D_00846348, arg0->unk10F4);
}
