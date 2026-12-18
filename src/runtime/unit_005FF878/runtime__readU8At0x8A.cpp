#include "types.h"
struct runtime__readU8At0x8ALayout {
    char pad0[0x8A];
    u8 unk8A;
};

extern "C" u8 runtime__readU8At0x8A(struct runtime__readU8At0x8ALayout *object) {
    return object->unk8A;
}
