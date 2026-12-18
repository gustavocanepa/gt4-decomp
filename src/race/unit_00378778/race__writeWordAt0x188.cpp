#include "types.h"

struct S_0037DBF0 { char pad[0x188]; s32 unk188; };

extern "C" void race__writeWordAt0x188(S_0037DBF0 *object, s32 value) {
    object->unk188 = value;
}
