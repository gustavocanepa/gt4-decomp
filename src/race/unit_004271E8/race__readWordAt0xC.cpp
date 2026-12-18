#include "types.h"

struct S { char pad[0xC]; s32 unkC; };

extern "C" s32 race__readWordAt0xC(S *object) {
    return object->unkC;
}
