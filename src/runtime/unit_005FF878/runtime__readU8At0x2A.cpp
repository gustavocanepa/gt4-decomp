#include "types.h"
struct runtime__readU8At0x2ALayout {
    char pad0[0x2A];
    u8 unk2A;
};

extern "C" u8 runtime__readU8At0x2A(struct runtime__readU8At0x2ALayout *object) {
    return object->unk2A;
}
