#include "types.h"

struct S { char pad[0x20]; s32 unk20; };

extern "C" s32 race__readWordAt0x20_00449188(S *object) {
    return object->unk20;
}
