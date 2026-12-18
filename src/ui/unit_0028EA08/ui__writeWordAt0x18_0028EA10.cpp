#include "types.h"

struct S_0028EA10 { char pad[0x18]; s32 unk18; };

extern "C" void ui__writeWordAt0x18_0028EA10(S_0028EA10 *object, s32 value) {
    object->unk18 = value;
}
