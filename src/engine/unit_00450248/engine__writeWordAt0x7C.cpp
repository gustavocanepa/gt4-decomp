#include "types.h"

struct S { char pad[0x7C]; s32 unk7C; };

extern "C" void engine__writeWordAt0x7C(S *object, s32 value) {
    object->unk7C = value;
}
