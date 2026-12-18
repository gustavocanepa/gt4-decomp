#include "types.h"
struct runtime__readU8At0x45Layout {
    char pad0[0x45];
    u8 unk45;
};

extern "C" u8 runtime__readU8At0x45(struct runtime__readU8At0x45Layout *object) {
    return object->unk45;
}
