#include "types.h"
struct runtime__readU8At0x30Layout {
    char pad0[0x30];
    u8 unk30;
};

extern "C" u8 runtime__readU8At0x30(struct runtime__readU8At0x30Layout *object) {
    return object->unk30;
}
