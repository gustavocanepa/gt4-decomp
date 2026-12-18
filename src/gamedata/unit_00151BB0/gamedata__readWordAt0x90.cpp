#include "types.h"

struct S_00154318 { char pad[0x90]; s32 unk90; };

extern "C" s32 gamedata__readWordAt0x90(S_00154318 *object) {
    return object->unk90;
}
