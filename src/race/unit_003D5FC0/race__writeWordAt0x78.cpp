#include "types.h"

struct S { char pad[0x78]; s32 unk78; };

extern "C" void race__writeWordAt0x78(S *object, s32 value) {
    object->unk78 = value;
}
