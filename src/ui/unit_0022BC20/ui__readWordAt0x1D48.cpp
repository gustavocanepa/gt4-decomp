#include "types.h"

struct S { char pad[0x1D48]; s32 unk1D48; };

extern "C" s32 ui__readWordAt0x1D48(S *object) {
    return object->unk1D48;
}
