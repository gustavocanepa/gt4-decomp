#include "types.h"

struct Obj { f32 unk0; };

extern "C" f32 engine__readFloatAt0x0(Obj *object) {
    return object->unk0;
}
