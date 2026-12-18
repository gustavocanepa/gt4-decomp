#include "types.h"

struct S { char pad[0x48]; f32 unk48; };

extern "C" void engine__writeFloatAt0x48_00451400(S *object, f32 value) {
    object->unk48 = value;
}
