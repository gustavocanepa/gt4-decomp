#include "types.h"

struct S { char pad[0x54]; s32 unk54; };

extern "C" void ui__writeWordAt0x54(S *object, s32 value) {
    object->unk54 = value;
}
