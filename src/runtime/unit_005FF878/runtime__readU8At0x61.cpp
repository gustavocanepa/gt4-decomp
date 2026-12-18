#include "types.h"
struct runtime__readU8At0x61Layout {
    char pad0[0x61];
    u8 unk61;
};

extern "C" u8 runtime__readU8At0x61(struct runtime__readU8At0x61Layout *object) {
    return object->unk61;
}
