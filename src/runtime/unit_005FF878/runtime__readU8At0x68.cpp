#include "types.h"
struct runtime__readU8At0x68Layout {
    char pad0[0x68];
    u8 unk68;
};

extern "C" u8 runtime__readU8At0x68(struct runtime__readU8At0x68Layout *object) {
    return object->unk68;
}
