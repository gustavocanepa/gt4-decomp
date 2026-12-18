#include "types.h"

struct S_001575A0 { char pad[0xA5C]; s32 unkA5C; };

extern "C" void mCarModelPS2__writeWordAt0xA5C(S_001575A0 *object, s32 value) {
    object->unkA5C = value;
}
