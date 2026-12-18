#include "types.h"

struct S { char pad[0xA30]; s32 unkA30; };

extern "C" void race__writeWordAt0xA30(S *object, s32 value) {
    object->unkA30 = value;
}
