#include "types.h"

struct S { char pad[0x80]; s32 unk80; };

extern "C" void engine__clearWordAt0x80(S *object) {
    object->unk80 = 0;
}
