#include "types.h"

struct Obj44FA10 { char pad[0x70]; f32 unk70; };

extern "C" f32 engine__readFloatAt0x70(Obj44FA10 *object) {
    return object->unk70;
}
