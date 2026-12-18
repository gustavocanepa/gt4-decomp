#include "types.h"

struct Obj_00267D10 { char pad[0x74]; f32 unk74; };

extern "C" f32 ui__readFloatAt0x74(Obj_00267D10 *object) {
    return object->unk74;
}
