#include "types.h"

struct Obj {
    char pad[0x10];
    s32 unk10;
};

extern "C" void adhoc__writeWordAt0x10_002FE258(Obj *object, s32 value) {
    object->unk10 = value;
}
