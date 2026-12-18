#include "types.h"

struct S { char pad[0xCC]; s32 unkCC; };

extern "C" void libstream__writeWordAt0xCC(S *object, s32 value) {
    object->unkCC = value;
}
