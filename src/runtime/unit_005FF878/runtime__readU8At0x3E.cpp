#include "types.h"
struct runtime__readU8At0x3ELayout {
    char pad0[0x3E];
    u8 unk3E;
};

extern "C" u8 runtime__readU8At0x3E(struct runtime__readU8At0x3ELayout *object) {
    return object->unk3E;
}
