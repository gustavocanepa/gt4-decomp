#include "types.h"

struct S { char pad[0x4C]; s32 unk4C; };

extern "C" void engine__writeWordAt0x4C(S *object, s32 value) {
    object->unk4C = value;
}
