#include "types.h"

struct Inner { char pad[0x18]; s32 unk18; };
struct Obj { char pad[0xA0]; Inner *unkA0; };

extern "C" void gamedata__writeWordAt0x18Via0xA0(Obj *arg0, s32 arg1) {
    arg0->unkA0->unk18 = arg1;
}
