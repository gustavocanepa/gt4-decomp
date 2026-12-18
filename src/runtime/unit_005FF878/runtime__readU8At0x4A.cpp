#include "types.h"
struct runtime__readU8At0x4ALayout {
    char pad0[0x4A];
    u8 unk4A;
};

extern "C" u8 runtime__readU8At0x4A(struct runtime__readU8At0x4ALayout *object) {
    return object->unk4A;
}
