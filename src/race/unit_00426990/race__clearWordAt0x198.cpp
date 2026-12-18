#include "types.h"

struct S { char pad[0x198]; s32 unk198; };

extern "C" void race__clearWordAt0x198(S *object) {
    object->unk198 = 0;
}
