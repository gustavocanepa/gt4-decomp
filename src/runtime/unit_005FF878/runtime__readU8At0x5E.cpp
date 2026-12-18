#include "types.h"
struct runtime__readU8At0x5ELayout {
    char pad0[0x5E];
    u8 unk5E;
};

extern "C" u8 runtime__readU8At0x5E(struct runtime__readU8At0x5ELayout *object) {
    return object->unk5E;
}
