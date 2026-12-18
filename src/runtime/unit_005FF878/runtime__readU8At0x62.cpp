#include "types.h"
struct runtime__readU8At0x62Layout {
    char pad0[0x62];
    u8 unk62;
};

extern "C" u8 runtime__readU8At0x62(struct runtime__readU8At0x62Layout *object) {
    return object->unk62;
}
