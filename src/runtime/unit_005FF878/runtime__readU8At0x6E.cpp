#include "types.h"
struct runtime__readU8At0x6ELayout {
    char pad0[0x6E];
    u8 unk6E;
};

extern "C" u8 runtime__readU8At0x6E(struct runtime__readU8At0x6ELayout *object) {
    return object->unk6E;
}
