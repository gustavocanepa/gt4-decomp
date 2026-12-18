#include "types.h"
struct runtime__readU8At0x42Layout {
    char pad0[0x42];
    u8 unk42;
};

extern "C" u8 runtime__readU8At0x42(struct runtime__readU8At0x42Layout *object) {
    return object->unk42;
}
