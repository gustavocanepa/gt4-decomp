#include "types.h"

struct S_0020C288 { char pad[0x14]; s32 unk14; };

extern "C" void ui__writeWordAt0x14_0020C288(S_0020C288 *object, s32 value) {
    object->unk14 = value;
}
