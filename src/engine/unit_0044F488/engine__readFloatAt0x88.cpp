#include "types.h"

struct Obj44FA70 { char pad[0x88]; f32 unk88; };

extern "C" f32 engine__readFloatAt0x88(Obj44FA70 *object) {
    return object->unk88;
}
