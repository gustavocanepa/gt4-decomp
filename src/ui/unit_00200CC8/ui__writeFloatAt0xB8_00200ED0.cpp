#include "types.h"

struct Obj { char pad[0xB8]; f32 unkB8; };

extern "C" void ui__writeFloatAt0xB8_00200ED0(Obj *object, f32 value) {
    object->unkB8 = value;
}
