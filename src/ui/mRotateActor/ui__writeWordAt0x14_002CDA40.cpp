#include "types.h"

struct S { char pad[0x14]; s32 unk14; };

extern "C" void ui__writeWordAt0x14_002CDA40(S *object, s32 value) {
    object->unk14 = value;
}
