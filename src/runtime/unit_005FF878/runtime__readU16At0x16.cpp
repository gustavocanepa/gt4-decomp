#include "types.h"
struct runtime__readU16At0x16Layout {
    char pad0[0x16];
    u16 unk16;
};

extern "C" u16 runtime__readU16At0x16(struct runtime__readU16At0x16Layout *object) {
    return object->unk16;
}
