#include "types.h"

struct Obj { char pad[0x664]; f32 unk664; };

extern "C" f32 race__readFloatAt0x664(Obj *object) {
    return object->unk664;
}
