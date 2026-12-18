#include "types.h"

struct S { char pad[0x70]; s32 unk70; };

extern "C" s32 RaceLanControlManager__readWordAt0x70(S *object) {
    return object->unk70;
}
