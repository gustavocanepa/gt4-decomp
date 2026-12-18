#include "types.h"

struct S { char pad[0xEC]; s32 unkEC; };

extern "C" void ui__writeWordAt0xEC(S *object, s32 value) {
    object->unkEC = value;
}
