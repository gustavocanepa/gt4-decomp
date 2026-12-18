#include "types.h"
struct runtime__readU8At0x10_006015E0Layout {
    char pad0[0x10];
    u8 unk10;
};

extern "C" u8 runtime__readU8At0x10_006015E0(struct runtime__readU8At0x10_006015E0Layout *object) {
    return object->unk10;
}
