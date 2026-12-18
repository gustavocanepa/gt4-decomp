#include "types.h"

struct Obj { char pad[0x1B]; s8 unk1B; };

extern "C" void engine__clearByteAt0x1B(Obj *object) {
    object->unk1B = 0;
}
