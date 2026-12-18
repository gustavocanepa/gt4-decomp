#include "types.h"

struct S_00345198 { char pad[0x658]; f32 unk658; };

extern "C" f32 race__readFloatAt0x658(S_00345198 *object) {
    return object->unk658;
}
