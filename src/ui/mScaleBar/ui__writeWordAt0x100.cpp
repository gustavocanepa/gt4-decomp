#include "types.h"

struct S_00238F70 { char pad[0x100]; s32 unk100; };

extern "C" void ui__writeWordAt0x100(S_00238F70 *object, s32 value) {
    object->unk100 = value;
}
