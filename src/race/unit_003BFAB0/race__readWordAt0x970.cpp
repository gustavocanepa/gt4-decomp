#include "types.h"

struct S { char pad[0x970]; s32 unk970; };

extern "C" s32 race__readWordAt0x970(S *object) {
    return object->unk970;
}
