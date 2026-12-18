#include "types.h"

struct Obj {
    char pad0[0x14];
    s32 unk14;
};

extern "C" void ui__writeWordAt0x14_0021A7B0(Obj *object, s32 value) {
    object->unk14 = value;
}
