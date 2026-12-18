#include "types.h"

struct Obj44F9D0 { char pad[0x60]; f32 unk60; };

extern "C" f32 engine__readFloatAt0x60(Obj44F9D0 *object) {
    return object->unk60;
}
