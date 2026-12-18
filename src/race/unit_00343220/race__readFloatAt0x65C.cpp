#include "types.h"

struct Obj { char pad[0x65C]; f32 unk65C; };

extern "C" f32 race__readFloatAt0x65C(Obj *object) {
    return object->unk65C;
}
