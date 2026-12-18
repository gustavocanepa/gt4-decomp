#include "types.h"

struct S_0038C108 { char pad[0x4]; s32 unk4; };

extern "C" void race__writeWordAt0x4(S_0038C108 *object, s32 value) {
    object->unk4 = value;
}
