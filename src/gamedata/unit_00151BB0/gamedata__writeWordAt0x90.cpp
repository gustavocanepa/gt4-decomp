#include "types.h"

struct S_00154310 { char pad[0x90]; s32 unk90; };

extern "C" void gamedata__writeWordAt0x90(S_00154310 *object, s32 value) {
    object->unk90 = value;
}
