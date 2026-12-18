#include "types.h"

struct S_00206878 { char pad[0xA8]; s32 unkA8; };

extern "C" s32 ui__readWordAt0xA8_00206878(S_00206878 *object) {
    return object->unkA8;
}
