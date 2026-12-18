#include "types.h"
struct runtime__readU8At0x1D0Layout {
    char pad0[0x1D0];
    u8 unk1D0;
};

extern "C" u8 runtime__readU8At0x1D0(struct runtime__readU8At0x1D0Layout *object) {
    return object->unk1D0;
}
