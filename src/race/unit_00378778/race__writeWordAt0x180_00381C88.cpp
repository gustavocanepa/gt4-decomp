#include "types.h"

struct S_00381C88 { char pad[0x180]; s32 unk180; };

extern "C" void race__writeWordAt0x180_00381C88(S_00381C88 *object, s32 value) {
    object->unk180 = value;
}
