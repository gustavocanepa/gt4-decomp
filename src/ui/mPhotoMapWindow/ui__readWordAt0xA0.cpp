#include "types.h"

struct S { char pad[0xA0]; s32 unkA0; };

extern "C" s32 ui__readWordAt0xA0(S *object) {
    return object->unkA0;
}
