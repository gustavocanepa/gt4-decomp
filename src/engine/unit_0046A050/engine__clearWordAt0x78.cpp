#include "types.h"

struct S { char pad[0x78]; s32 unk78; };

extern "C" void engine__clearWordAt0x78(S *object) {
    object->unk78 = 0;
}
