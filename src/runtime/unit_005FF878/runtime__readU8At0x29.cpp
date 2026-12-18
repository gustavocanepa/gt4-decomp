#include "types.h"
struct runtime__readU8At0x29Layout {
    char pad0[0x29];
    u8 unk29;
};

extern "C" u8 runtime__readU8At0x29(struct runtime__readU8At0x29Layout *object) {
    return object->unk29;
}
