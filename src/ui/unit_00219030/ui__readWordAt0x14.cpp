#include "types.h"

struct S { char pad[0x14]; s32 unk14; };

extern "C" s32 ui__readWordAt0x14(S *object) {
    return object->unk14;
}
