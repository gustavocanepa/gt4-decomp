#include "types.h"

struct Obj {
    char pad[0x30];
    s32 unk30;
    char pad2[0x68 - 0x34];
    s32 unk68;
};

extern "C" void race__writeWordPairAt0x30And0x68(Obj *arg0, s32 arg1) {
    arg0->unk30 = arg1;
    arg0->unk68 = 0;
}
