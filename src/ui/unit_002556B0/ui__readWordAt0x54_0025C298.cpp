#include "types.h"

struct S_0025C298 { char pad[0x54]; s32 unk54; };

extern "C" s32 ui__readWordAt0x54_0025C298(S_0025C298 *object) {
    return object->unk54;
}
