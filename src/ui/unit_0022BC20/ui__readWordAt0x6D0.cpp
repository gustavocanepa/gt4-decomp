#include "types.h"

struct Obj { char pad[0x6D0]; s32 unk6D0; };

extern "C" s32 ui__readWordAt0x6D0(Obj *object) {
    return object->unk6D0;
}
