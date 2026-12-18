#include "types.h"

struct S { char pad[0x54]; s32 unk54; };

extern "C" s32 ui__readWordAt0x54_0025C2A0(S *object) {
    return object->unk54;
}
