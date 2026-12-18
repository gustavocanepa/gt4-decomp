#include "types.h"
struct runtime__readU8At0x5DLayout {
    char pad0[0x5D];
    u8 unk5D;
};

extern "C" u8 runtime__readU8At0x5D(struct runtime__readU8At0x5DLayout *object) {
    return object->unk5D;
}
