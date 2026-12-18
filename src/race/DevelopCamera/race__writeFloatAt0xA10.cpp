#include "types.h"

struct Obj_00374118 { char pad[0xA10]; f32 unkA10; };

extern "C" void race__writeFloatAt0xA10(Obj_00374118 *object, f32 value) {
    object->unkA10 = value;
}
