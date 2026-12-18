#include "types.h"

struct S { char pad[0x20]; s32 unk20; };

extern "C" s32 adhoc__readWordAt0x20_003065A8(S *object) {
    return object->unk20;
}
