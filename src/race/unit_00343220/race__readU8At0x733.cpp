#include "types.h"
struct race__readU8At0x733Layout {
    char pad0[0x733];
    u8 unk733;
};

extern "C" u8 race__readU8At0x733(struct race__readU8At0x733Layout *object) {
    return object->unk733;
}
