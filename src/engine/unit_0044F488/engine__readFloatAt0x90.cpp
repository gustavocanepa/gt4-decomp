#include "types.h"

struct Obj { char pad[0x90]; f32 unk90; };

extern "C" f32 engine__readFloatAt0x90(Obj *object) {
    return object->unk90;
}
