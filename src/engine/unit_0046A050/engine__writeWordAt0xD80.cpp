#include "types.h"

struct S_0046CFA0 { char pad[0xD80]; s32 unkD80; };

extern "C" void engine__writeWordAt0xD80(S_0046CFA0 *object, s32 value) {
    object->unkD80 = value;
}
