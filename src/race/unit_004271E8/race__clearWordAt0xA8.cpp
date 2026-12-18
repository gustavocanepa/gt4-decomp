#include "types.h"

struct S { char pad[0xA8]; s32 unkA8; };

extern "C" void race__clearWordAt0xA8(S *object) {
    object->unkA8 = 0;
}
