#include "types.h"

struct S_003AB450 { char pad[0x1C]; s32 unk1C; };

extern "C" void race__clearWordAt0x1C(S_003AB450 *object) {
    object->unk1C = 0;
}
