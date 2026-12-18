#include "types.h"
struct runtime__readU8At0x55Layout {
    char pad0[0x55];
    u8 unk55;
};

extern "C" u8 runtime__readU8At0x55(struct runtime__readU8At0x55Layout *object) {
    return object->unk55;
}
