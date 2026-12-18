#include "types.h"

struct S { char pad[0x18C]; s32 unk18C; };

extern "C" s32 race__readWordAt0x18C(S *object) {
    return object->unk18C;
}
