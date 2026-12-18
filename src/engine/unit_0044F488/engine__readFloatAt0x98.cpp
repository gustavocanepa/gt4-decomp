#include "types.h"

struct Obj { char pad[0x98]; f32 unk98; };

extern "C" f32 engine__readFloatAt0x98(Obj *object) {
    return object->unk98;
}
