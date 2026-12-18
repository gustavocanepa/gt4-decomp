#include "types.h"

struct Obj { char pad[0x43C]; s32 unk43C; };

extern "C" s32 engine__readWordAt0x43C(Obj *object) {
    return object->unk43C;
}
