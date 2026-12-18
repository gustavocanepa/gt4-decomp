#include "types.h"

struct Obj { char pad[0x6C4]; s8 unk6C4; };

extern "C" void race__clearByteAt0x6C4(Obj *object) {
    object->unk6C4 = 0;
}
