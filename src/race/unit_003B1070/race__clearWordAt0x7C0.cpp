#include "types.h"

struct S_003B1840 { char pad[0x7C0]; s32 unk7C0; };

extern "C" void race__clearWordAt0x7C0(S_003B1840 *object) {
    object->unk7C0 = 0;
}
