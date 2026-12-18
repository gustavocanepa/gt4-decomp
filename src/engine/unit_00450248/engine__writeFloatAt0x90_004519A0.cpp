#include "types.h"

struct S { char pad[0x90]; f32 unk90; };

extern "C" void engine__writeFloatAt0x90_004519A0(S *object, f32 value) {
    object->unk90 = value;
}
