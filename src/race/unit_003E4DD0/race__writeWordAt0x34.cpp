#include "types.h"

struct S { char pad[0x34]; s32 unk34; };

extern "C" void race__writeWordAt0x34(S *object, s32 value) {
    object->unk34 = value;
}
