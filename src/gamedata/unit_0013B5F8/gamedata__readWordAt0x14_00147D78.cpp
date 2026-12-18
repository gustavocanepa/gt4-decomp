#include "types.h"

struct S { char pad[0x14]; s32 unk14; };

extern "C" s32 gamedata__readWordAt0x14_00147D78(S *object) {
    return object->unk14;
}
