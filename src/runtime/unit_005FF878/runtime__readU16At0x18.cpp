#include "types.h"
struct runtime__readU16At0x18Layout {
    char pad0[0x18];
    u16 unk18;
};

extern "C" u16 runtime__readU16At0x18(struct runtime__readU16At0x18Layout *object) {
    return object->unk18;
}
