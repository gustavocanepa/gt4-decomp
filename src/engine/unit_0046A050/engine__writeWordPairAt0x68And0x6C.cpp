#include "types.h"

struct Obj { char pad[0x68]; s32 unk68; s32 unk6C; };

extern "C" void engine__writeWordPairAt0x68And0x6C(Obj *arg0, s32 arg1) {
    arg0->unk68 = arg1;
    arg0->unk6C = 0;
}
