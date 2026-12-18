#include "types.h"

struct S { char pad[0x77C]; s32 unk77C; };

extern "C" s32 libstream__readWordAt0x77C(S *object) {
    return object->unk77C;
}
