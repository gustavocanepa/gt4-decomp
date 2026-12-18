#include "types.h"

struct S_0021A7D8 { char pad[0x20]; s32 unk20; };

extern "C" s32 ui__readWordAt0x20_0021A7D8(S_0021A7D8 *object) {
    return object->unk20;
}
