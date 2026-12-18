#include "types.h"

struct Obj { char pad[0x547]; s8 unk547; };

extern "C" void race__writeByteAt0x547(Obj *object, s8 value) {
    object->unk547 = value;
}
