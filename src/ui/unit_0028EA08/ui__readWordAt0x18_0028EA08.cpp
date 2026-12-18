#include "types.h"

struct S { char pad[0x18]; s32 unk18; };

extern "C" s32 ui__readWordAt0x18_0028EA08(S *object) {
    return object->unk18;
}
