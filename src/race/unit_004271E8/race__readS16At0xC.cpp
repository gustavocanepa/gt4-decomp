#include "types.h"

struct Obj { char pad[0xC]; s16 unkC; };

extern "C" s16 race__readS16At0xC(Obj *object) {
    return object->unkC;
}
