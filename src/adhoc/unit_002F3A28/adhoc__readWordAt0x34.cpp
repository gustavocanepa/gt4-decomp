#include "types.h"

struct Obj { char pad[0x34]; s32 unk34; };

extern "C" s32 adhoc__readWordAt0x34(Obj *object) {
    return object->unk34;
}
