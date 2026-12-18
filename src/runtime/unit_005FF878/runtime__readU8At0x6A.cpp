#include "types.h"
struct runtime__readU8At0x6ALayout {
    char pad0[0x6A];
    u8 unk6A;
};

extern "C" u8 runtime__readU8At0x6A(struct runtime__readU8At0x6ALayout *object) {
    return object->unk6A;
}
