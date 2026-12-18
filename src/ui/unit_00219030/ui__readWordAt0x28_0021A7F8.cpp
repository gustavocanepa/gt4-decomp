#include "types.h"

struct S { char pad[0x28]; s32 unk28; };

extern "C" s32 ui__readWordAt0x28_0021A7F8(S *object) {
    return object->unk28;
}
