#include "types.h"

struct S_00453480 { char pad[0x5B8]; s32 unk5B8; };

extern "C" void engine__writeWordAt0x5B8(S_00453480 *object, s32 value) {
    object->unk5B8 = value;
}
