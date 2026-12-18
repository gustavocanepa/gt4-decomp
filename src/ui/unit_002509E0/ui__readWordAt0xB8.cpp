#include "types.h"

struct S_00251BD0 { char pad[0xB8]; s32 unkB8; };

extern "C" s32 ui__readWordAt0xB8(S_00251BD0 *object) {
    return object->unkB8;
}
