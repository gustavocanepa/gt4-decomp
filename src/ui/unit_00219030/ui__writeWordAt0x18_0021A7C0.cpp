#include "types.h"

struct S { char pad[0x18]; s32 unk18; };

extern "C" void ui__writeWordAt0x18_0021A7C0(S *object, s32 value) {
    object->unk18 = value;
}
