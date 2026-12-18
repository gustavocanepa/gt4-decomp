#include "types.h"
struct runtime__readU8At0x54Layout {
    char pad0[0x54];
    u8 unk54;
};

extern "C" u8 runtime__readU8At0x54(struct runtime__readU8At0x54Layout *object) {
    return object->unk54;
}
