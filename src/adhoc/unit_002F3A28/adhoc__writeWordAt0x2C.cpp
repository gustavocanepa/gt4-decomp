#include "types.h"

struct S { char pad[0x2C]; s32 unk2C; };

extern "C" void adhoc__writeWordAt0x2C(S *object, s32 value) {
    object->unk2C = value;
}
