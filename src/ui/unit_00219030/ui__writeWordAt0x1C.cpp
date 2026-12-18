#include "types.h"

struct S { char pad[0x1C]; s32 unk1C; };

extern "C" void ui__writeWordAt0x1C(S *object, s32 value) {
    object->unk1C = value;
}
