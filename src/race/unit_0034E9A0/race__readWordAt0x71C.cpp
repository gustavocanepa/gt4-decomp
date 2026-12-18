#include "types.h"

struct S { char pad[0x71C]; s32 unk71C; };

extern "C" s32 race__readWordAt0x71C(S *object) {
    return object->unk71C;
}
