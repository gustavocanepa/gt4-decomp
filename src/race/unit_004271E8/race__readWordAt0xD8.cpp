#include "types.h"

struct S_00427448 { char pad[0xD8]; s32 unkD8; };

extern "C" s32 race__readWordAt0xD8(S_00427448 *object) {
    return object->unkD8;
}
