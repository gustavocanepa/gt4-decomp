#include "types.h"

struct S { char pad[8]; s32 unk8; };

extern "C" s32 ui__readWordAt0x8(S *object) {
    return object->unk8;
}
