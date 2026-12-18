#include "types.h"
struct runtime__readU8At0x71Layout {
    char pad0[0x71];
    u8 unk71;
};

extern "C" u8 runtime__readU8At0x71(struct runtime__readU8At0x71Layout *object) {
    return object->unk71;
}
