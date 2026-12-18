#include "types.h"

struct Obj { char pad[0x58]; f32 unk58; };

extern "C" f32 engine__readFloatAt0x58(Obj *object) {
    return object->unk58;
}
