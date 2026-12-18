#include "types.h"

struct S_0029F790 { char pad[0xC0]; s32 unkC0; };

extern "C" void ui__writeWordAt0xC0_0029F790(S_0029F790 *object, s32 value) {
    object->unkC0 = value;
}
