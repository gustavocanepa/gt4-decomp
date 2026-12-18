#include "types.h"

struct Obj { char pad[0x694]; s16 unk694; };

extern "C" void race__clearHalfwordAt0x694(Obj *object) {
    object->unk694 = 0;
}
