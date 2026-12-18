#include "types.h"

struct Obj { char pad[0x438]; s32 unk438; };

extern "C" s32 engine__readWordAt0x438(Obj *object) {
    return object->unk438;
}
