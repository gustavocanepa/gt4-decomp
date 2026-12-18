#include "types.h"
struct runtime__readU8At0x65Layout {
    char pad0[0x65];
    u8 unk65;
};

extern "C" u8 runtime__readU8At0x65(struct runtime__readU8At0x65Layout *object) {
    return object->unk65;
}
