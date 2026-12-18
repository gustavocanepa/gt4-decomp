#include "types.h"

struct Obj44F960 { char pad[0x44]; f32 unk44; };

extern "C" f32 engine__readFloatAt0x44(Obj44F960 *object) {
    return object->unk44;
}
