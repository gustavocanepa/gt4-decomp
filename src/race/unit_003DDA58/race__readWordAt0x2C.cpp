#include "types.h"

struct S { char pad[0x2C]; s32 unk2C; };

extern "C" s32 race__readWordAt0x2C(S *object) {
    return object->unk2C;
}
