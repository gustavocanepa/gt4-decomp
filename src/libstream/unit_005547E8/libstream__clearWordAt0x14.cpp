#include "types.h"

struct S { char pad[0x14]; s32 unk14; };

extern "C" void libstream__clearWordAt0x14(S *object) {
    object->unk14 = 0;
}
