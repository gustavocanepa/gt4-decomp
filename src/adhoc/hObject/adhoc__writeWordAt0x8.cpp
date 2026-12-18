#include "types.h"

struct S_00309CF8 { char pad[0x8]; s32 unk8; };

extern "C" void adhoc__writeWordAt0x8(S_00309CF8 *object, s32 value) {
    object->unk8 = value;
}
