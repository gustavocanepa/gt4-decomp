#include "types.h"

struct Obj { char pad[0x50]; f32 unk50; };

extern "C" f32 race__readFloatAt0x50(Obj *object) {
    return object->unk50;
}
