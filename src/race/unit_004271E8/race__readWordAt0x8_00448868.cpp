#include "types.h"

struct S { char pad[0x8]; s32 unk8; };

extern "C" s32 race__readWordAt0x8_00448868(S *object) {
    return object->unk8;
}
