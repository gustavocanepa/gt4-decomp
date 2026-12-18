#include "types.h"

struct S { char pad[0x860]; s32 unk860; };

extern "C" void network__clearWordAt0x860(S *object) {
    object->unk860 = 0;
}
