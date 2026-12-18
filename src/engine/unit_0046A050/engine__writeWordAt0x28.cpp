#include "types.h"

struct S { char pad[0x28]; s32 unk28; };

extern "C" void engine__writeWordAt0x28(S *object, s32 value) {
    object->unk28 = value;
}
