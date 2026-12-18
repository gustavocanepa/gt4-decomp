#include "types.h"

struct S_00206870 { char pad[0xA8]; s32 unkA8; };

extern "C" s32 ui__readWordAt0xA8_00206870(S_00206870 *object) {
    return object->unkA8;
}
