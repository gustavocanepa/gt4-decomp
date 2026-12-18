#include "types.h"

struct S { char pad[0x180]; s32 unk180; };

extern "C" void race__writeWordAt0x180_00380E40(S *object, s32 value) {
    object->unk180 = value;
}
