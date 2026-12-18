#include "types.h"

struct S_00254888 { char pad[0x14]; s32 unk14; };

extern "C" void ui__writeWordAt0x14_00254888(S_00254888 *object, s32 value) {
    object->unk14 = value;
}
