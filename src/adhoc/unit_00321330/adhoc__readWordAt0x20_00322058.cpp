#include "types.h"

struct S_00322058 { char pad[0x20]; s32 unk20; };

extern "C" s32 adhoc__readWordAt0x20_00322058(S_00322058 *object) {
    return object->unk20;
}
