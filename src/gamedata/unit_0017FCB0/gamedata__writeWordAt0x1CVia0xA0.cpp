#include "types.h"

struct Inner { char pad[0x1C]; s32 unk1C; };
struct Obj { char pad[0xA0]; Inner *unkA0; };

extern "C" void gamedata__writeWordAt0x1CVia0xA0(Obj *arg0, s32 arg1) {
    arg0->unkA0->unk1C = arg1;
}
