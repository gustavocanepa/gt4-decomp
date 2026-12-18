#include "types.h"

struct S { char pad[0x1C]; s32 unk1C; };

extern "C" s32 adhoc__readWordAt0x1C(S *object) {
    return object->unk1C;
}
