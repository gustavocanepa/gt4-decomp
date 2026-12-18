#include "types.h"
struct runtime__readU8At0x63Layout {
    char pad0[0x63];
    u8 unk63;
};

extern "C" u8 runtime__readU8At0x63(struct runtime__readU8At0x63Layout *object) {
    return object->unk63;
}
