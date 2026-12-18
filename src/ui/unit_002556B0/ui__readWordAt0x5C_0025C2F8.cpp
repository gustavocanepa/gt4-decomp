#include "types.h"

struct S { char pad[0x5C]; s32 unk5C; };

extern "C" s32 ui__readWordAt0x5C_0025C2F8(S *object) {
    return object->unk5C;
}
