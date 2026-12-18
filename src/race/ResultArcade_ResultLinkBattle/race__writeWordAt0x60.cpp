#include "types.h"

struct S { char pad[0x60]; s32 unk60; };

extern "C" void race__writeWordAt0x60(S *object, s32 value) {
    object->unk60 = value;
}
