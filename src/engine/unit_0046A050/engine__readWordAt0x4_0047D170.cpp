#include "types.h"

struct S { char pad[4]; s32 unk4; };

extern "C" s32 engine__readWordAt0x4_0047D170(S *object) {
    return object->unk4;
}
