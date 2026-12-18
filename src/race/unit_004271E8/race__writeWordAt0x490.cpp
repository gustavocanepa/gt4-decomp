#include "types.h"

struct S { char pad[0x490]; s32 unk490; };

extern "C" void race__writeWordAt0x490(S *object, s32 value) {
    object->unk490 = value;
}
