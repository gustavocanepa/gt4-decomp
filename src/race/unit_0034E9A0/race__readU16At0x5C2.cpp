#include "types.h"
struct race__readU16At0x5C2Layout {
    char pad0[0x5C2];
    u16 unk5C2;
};

extern "C" u16 race__readU16At0x5C2(struct race__readU16At0x5C2Layout *object) {
    return object->unk5C2;
}
