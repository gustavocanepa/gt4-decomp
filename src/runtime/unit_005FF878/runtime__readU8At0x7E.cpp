#include "types.h"
struct runtime__readU8At0x7ELayout {
    char pad0[0x7E];
    u8 unk7E;
};

extern "C" u8 runtime__readU8At0x7E(struct runtime__readU8At0x7ELayout *object) {
    return object->unk7E;
}
