#include "types.h"
struct runtime__readU8At0x26ALayout {
    char pad0[0x26A];
    u8 unk26A;
};

extern "C" u8 runtime__readU8At0x26A(struct runtime__readU8At0x26ALayout *object) {
    return object->unk26A;
}
