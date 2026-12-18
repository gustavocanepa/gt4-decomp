#include "types.h"

struct Obj { char pad[0x8C]; f32 unk8C; };

extern "C" void gamedata__writeFloatAt0x8C(Obj *object, f32 value) {
    object->unk8C = value;
}
