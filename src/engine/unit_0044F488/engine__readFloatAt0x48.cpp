#include "types.h"

struct Obj { char pad[0x48]; f32 unk48; };

extern "C" f32 engine__readFloatAt0x48(Obj *object) {
    return object->unk48;
}
