#include "types.h"
struct runtime__readU8At0x40Layout {
    char pad0[0x40];
    u8 unk40;
};

extern "C" u8 runtime__readU8At0x40(struct runtime__readU8At0x40Layout *object) {
    return object->unk40;
}
