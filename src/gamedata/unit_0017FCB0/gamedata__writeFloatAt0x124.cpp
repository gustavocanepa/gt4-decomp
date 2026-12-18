#include "types.h"

struct S { char pad[0x124]; f32 unk124; };

extern "C" void gamedata__writeFloatAt0x124(S *object, f32 value) {
    object->unk124 = value;
}
