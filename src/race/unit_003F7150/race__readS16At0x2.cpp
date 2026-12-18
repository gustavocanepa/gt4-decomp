#include "types.h"

struct Obj { char pad[0x2]; s16 unk2; };

extern "C" s16 race__readS16At0x2(Obj *object) {
    return object->unk2;
}
