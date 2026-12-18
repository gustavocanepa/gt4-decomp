#include "types.h"

struct S { char pad[0x6D8]; s32 unk6D8; };

extern "C" s32 ui__readWordAt0x6D8_00231098(S *object) {
    return object->unk6D8;
}
