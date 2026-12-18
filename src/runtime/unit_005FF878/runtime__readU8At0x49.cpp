#include "types.h"
struct runtime__readU8At0x49Layout {
    char pad0[0x49];
    u8 unk49;
};

extern "C" u8 runtime__readU8At0x49(struct runtime__readU8At0x49Layout *object) {
    return object->unk49;
}
