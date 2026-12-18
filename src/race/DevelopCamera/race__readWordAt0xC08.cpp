#include "types.h"

struct S { char pad[0xC08]; s32 unkC08; };

extern "C" s32 race__readWordAt0xC08(S *object) {
    return object->unkC08;
}
