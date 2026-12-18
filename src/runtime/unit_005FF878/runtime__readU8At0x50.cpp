#include "types.h"
struct runtime__readU8At0x50Layout {
    char pad0[0x50];
    u8 unk50;
};

extern "C" u8 runtime__readU8At0x50(struct runtime__readU8At0x50Layout *object) {
    return object->unk50;
}
