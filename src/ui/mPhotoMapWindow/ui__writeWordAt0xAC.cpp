#include "types.h"

struct S { char pad[0xAC]; s32 unkAC; };

extern "C" void ui__writeWordAt0xAC(S *object, s32 value) {
    object->unkAC = value;
}
