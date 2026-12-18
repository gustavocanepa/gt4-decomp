#include "types.h"
struct runtime__readU8At0x85Layout {
    char pad0[0x85];
    u8 unk85;
};

extern "C" u8 runtime__readU8At0x85(struct runtime__readU8At0x85Layout *object) {
    return object->unk85;
}
