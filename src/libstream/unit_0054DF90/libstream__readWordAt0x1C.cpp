#include "types.h"

struct S_0054FA40 { char pad[0x1C]; s32 unk1C; };

extern "C" s32 libstream__readWordAt0x1C(S_0054FA40 *object) {
    return object->unk1C;
}
