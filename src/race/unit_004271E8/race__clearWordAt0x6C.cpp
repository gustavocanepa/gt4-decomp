#include "types.h"

struct S { char pad[0x6C]; s32 unk6C; };

extern "C" void race__clearWordAt0x6C(S *object) {
    object->unk6C = 0;
}
