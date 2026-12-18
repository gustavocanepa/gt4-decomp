#include "types.h"

struct S { char pad[0x9BC]; s32 unk9BC; };

extern "C" void race__writeWordAt0x9BC(S *object, s32 value) {
    object->unk9BC = value;
}
