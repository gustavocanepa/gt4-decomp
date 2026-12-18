#include "types.h"

struct S_00200EA8 { char pad[0xB0]; f32 unkB0; };

extern "C" f32 ui__readFloatAt0xB0(S_00200EA8 *object) {
    return object->unkB0;
}
