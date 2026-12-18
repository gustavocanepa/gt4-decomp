#include "types.h"

struct Obj {
    char pad[0xC];
    s32 unkC;
};

extern "C" void network__writeWordAt0xC(Obj *object, s32 value) {
    object->unkC = value;
}
