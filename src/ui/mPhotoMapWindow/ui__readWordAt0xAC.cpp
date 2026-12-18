#include "types.h"

struct S { char pad[0xAC]; s32 unkAC; };

extern "C" s32 ui__readWordAt0xAC(S *object) {
    return object->unkAC;
}
