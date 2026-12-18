#include "types.h"

struct S { char pad[0x1AC]; s32 unk1AC; };

extern "C" void race__writeWordAt0x1AC(S *object, s32 value) {
    object->unk1AC = value;
}
