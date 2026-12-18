#include "types.h"

struct Obj { char pad[0xC]; f32 unkC; };

extern "C" f32 engine__readFloatAt0xC(Obj *object) {
    return object->unkC;
}
