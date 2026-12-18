#include "types.h"

struct Obj { char pad[0xC0]; s32 unkC0; };

extern "C" s32 ui__readWordAt0xC0_00238F58(Obj *object) {
    return object->unkC0;
}
