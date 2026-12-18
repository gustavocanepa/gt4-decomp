#include "types.h"
struct runtime__readU8At0x5BLayout {
    char pad0[0x5B];
    u8 unk5B;
};

extern "C" u8 runtime__readU8At0x5B(struct runtime__readU8At0x5BLayout *object) {
    return object->unk5B;
}
