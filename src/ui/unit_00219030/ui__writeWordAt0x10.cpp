#include "types.h"

struct S { char pad[0x10]; s32 unk10; };

extern "C" void ui__writeWordAt0x10(S *object, s32 value) {
    object->unk10 = value;
}
