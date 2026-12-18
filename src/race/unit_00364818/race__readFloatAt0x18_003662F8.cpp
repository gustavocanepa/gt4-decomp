#include "types.h"

struct Obj { char pad[0x18]; f32 unk18; };

extern "C" f32 race__readFloatAt0x18_003662F8(Obj *object) {
    return object->unk18;
}
