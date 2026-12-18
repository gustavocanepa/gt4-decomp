#include "types.h"

struct S { char pad[0x788]; f32 unk788; };

extern "C" void race__writeFloatAt0x788(S *object, f32 value) {
    object->unk788 = value;
}
