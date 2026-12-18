#include "types.h"

struct S_003446A0 { char pad[0x590]; f32 unk590; };

extern "C" f32 race__readFloatAt0x590(S_003446A0 *object) {
    return object->unk590;
}
