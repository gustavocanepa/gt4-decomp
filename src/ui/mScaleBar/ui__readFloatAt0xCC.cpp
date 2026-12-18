#include "types.h"

struct Obj { char pad[0xCC]; f32 unkCC; };

extern "C" f32 ui__readFloatAt0xCC(Obj *object) {
    return object->unkCC;
}
