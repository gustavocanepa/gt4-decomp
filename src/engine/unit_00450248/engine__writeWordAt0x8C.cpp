#include "types.h"

struct S { char pad[0x8C]; s32 unk8C; };

extern "C" void engine__writeWordAt0x8C(S *object, s32 value) {
    object->unk8C = value;
}
