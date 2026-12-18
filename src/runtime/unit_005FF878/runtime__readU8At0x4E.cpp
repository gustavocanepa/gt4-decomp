#include "types.h"
struct runtime__readU8At0x4ELayout {
    char pad0[0x4E];
    u8 unk4E;
};

extern "C" u8 runtime__readU8At0x4E(struct runtime__readU8At0x4ELayout *object) {
    return object->unk4E;
}
