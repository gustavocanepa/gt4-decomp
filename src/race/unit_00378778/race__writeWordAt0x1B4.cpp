#include "types.h"

struct S { char pad[0x1B4]; s32 unk1B4; };

extern "C" void race__writeWordAt0x1B4(S *object, s32 value) {
    object->unk1B4 = value;
}
