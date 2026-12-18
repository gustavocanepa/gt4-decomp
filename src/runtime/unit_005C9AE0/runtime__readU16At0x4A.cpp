#include "types.h"
struct runtime__readU16At0x4ALayout {
    char pad0[0x4A];
    u16 unk4A;
};

extern "C" u16 runtime__readU16At0x4A(struct runtime__readU16At0x4ALayout *object) {
    return object->unk4A;
}
