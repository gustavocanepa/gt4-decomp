#include "types.h"

struct S_0021A7E0 { char pad[0x20]; s32 unk20; };

extern "C" void ui__writeWordAt0x20(S_0021A7E0 *object, s32 value) {
    object->unk20 = value;
}
