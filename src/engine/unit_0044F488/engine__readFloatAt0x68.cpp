#include "types.h"

struct Obj { char pad[0x68]; f32 unk68; };

extern "C" f32 engine__readFloatAt0x68(Obj *object) {
    return object->unk68;
}
