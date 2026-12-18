#include "types.h"
struct runtime__readU8At0x5ALayout {
    char pad0[0x5A];
    u8 unk5A;
};

extern "C" u8 runtime__readU8At0x5A(struct runtime__readU8At0x5ALayout *object) {
    return object->unk5A;
}
