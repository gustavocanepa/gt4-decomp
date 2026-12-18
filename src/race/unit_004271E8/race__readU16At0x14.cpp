#include "types.h"
struct race__readU16At0x14Layout {
    char pad0[0x14];
    u16 unk14;
};

extern "C" u16 race__readU16At0x14(struct race__readU16At0x14Layout *object) {
    return object->unk14;
}
