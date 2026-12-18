#include "types.h"

struct S { char pad[0xC10]; s32 unkC10; };

extern "C" s32 race__readWordAt0xC10(S *object) {
    return object->unkC10;
}
