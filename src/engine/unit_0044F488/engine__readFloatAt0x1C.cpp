#include "types.h"

struct Obj44F8C0 { char pad[0x1C]; f32 unk1C; };

extern "C" f32 engine__readFloatAt0x1C(Obj44F8C0 *object) {
    return object->unk1C;
}
