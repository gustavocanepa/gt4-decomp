#include "types.h"

struct S_00557F88 { char pad[0x780]; s32 unk780; };

extern "C" void libstream__clearWordAt0x780(S_00557F88 *object) {
    object->unk780 = 0;
}
