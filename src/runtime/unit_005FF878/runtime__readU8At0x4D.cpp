#include "types.h"
struct runtime__readU8At0x4DLayout {
    char pad0[0x4D];
    u8 unk4D;
};

extern "C" u8 runtime__readU8At0x4D(struct runtime__readU8At0x4DLayout *object) {
    return object->unk4D;
}
