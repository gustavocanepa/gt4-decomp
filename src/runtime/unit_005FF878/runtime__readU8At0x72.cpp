#include "types.h"
struct runtime__readU8At0x72Layout {
    char pad0[0x72];
    u8 unk72;
};

extern "C" u8 runtime__readU8At0x72(struct runtime__readU8At0x72Layout *object) {
    return object->unk72;
}
