#include "types.h"

struct S { char pad[0x174]; s32 unk174; };

extern "C" s32 race__readWordAt0x174(S *object) {
    return object->unk174;
}
