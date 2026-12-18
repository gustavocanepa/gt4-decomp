#include "types.h"

struct S_0013ACC0 { char pad[0x2B4]; s32 unk2B4; };

extern "C" s32 gamedata__readWordAt0x2B4(S_0013ACC0 *object) {
    return object->unk2B4;
}
