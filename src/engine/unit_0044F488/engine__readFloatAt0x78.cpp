#include "types.h"

struct Obj { char pad[0x78]; f32 unk78; };

extern "C" f32 engine__readFloatAt0x78(Obj *object) {
    return object->unk78;
}
