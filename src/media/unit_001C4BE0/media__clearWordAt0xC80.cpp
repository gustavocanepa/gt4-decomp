#include "types.h"

struct S { char pad[0xC80]; s32 unkC80; };

extern "C" void media__clearWordAt0xC80(S *object) {
    object->unkC80 = 0;
}
