#include "types.h"
struct runtime__readU8At0x74Layout {
    char pad0[0x74];
    u8 unk74;
};

extern "C" u8 runtime__readU8At0x74(struct runtime__readU8At0x74Layout *object) {
    return object->unk74;
}
