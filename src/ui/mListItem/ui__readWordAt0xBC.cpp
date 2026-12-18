#include "types.h"

struct S { char pad[0xBC]; s32 unkBC; };

extern "C" s32 ui__readWordAt0xBC(S *object) {
    return object->unkBC;
}
