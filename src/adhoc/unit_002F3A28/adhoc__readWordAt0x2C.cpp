#include "types.h"

struct S_002F3A28 { char pad[0x2C]; s32 unk2C; };

extern "C" s32 adhoc__readWordAt0x2C(S_002F3A28 *object) {
    return object->unk2C;
}
