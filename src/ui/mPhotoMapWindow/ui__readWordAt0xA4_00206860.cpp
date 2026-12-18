#include "types.h"

struct S { char pad[0xA4]; s32 unkA4; };

extern "C" s32 ui__readWordAt0xA4_00206860(S *object) {
    return object->unkA4;
}
