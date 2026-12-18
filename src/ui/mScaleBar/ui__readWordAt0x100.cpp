#include "types.h"

struct S_00238F68 { char pad[0x100]; s32 unk100; };

extern "C" s32 ui__readWordAt0x100(S_00238F68 *object) {
    return object->unk100;
}
