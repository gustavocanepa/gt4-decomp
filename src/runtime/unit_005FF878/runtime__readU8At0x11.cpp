#include "types.h"
struct runtime__readU8At0x11Layout {
    char pad0[0x11];
    u8 unk11;
};

extern "C" u8 runtime__readU8At0x11(struct runtime__readU8At0x11Layout *object) {
    return object->unk11;
}
