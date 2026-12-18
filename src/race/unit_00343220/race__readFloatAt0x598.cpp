#include "types.h"

struct Obj { char pad[0x598]; f32 unk598; };

extern "C" f32 race__readFloatAt0x598(Obj *object) {
    return object->unk598;
}
