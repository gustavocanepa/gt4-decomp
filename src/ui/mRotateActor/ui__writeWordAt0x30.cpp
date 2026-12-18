#include "types.h"

struct S { char pad[0x30]; s32 unk30; };

extern "C" void ui__writeWordAt0x30(S *object, s32 value) {
    object->unk30 = value;
}
