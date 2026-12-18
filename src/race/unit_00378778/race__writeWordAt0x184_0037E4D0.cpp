#include "types.h"

struct S { char pad[0x184]; s32 unk184; };

extern "C" void race__writeWordAt0x184_0037E4D0(S *object, s32 value) {
    object->unk184 = value;
}
