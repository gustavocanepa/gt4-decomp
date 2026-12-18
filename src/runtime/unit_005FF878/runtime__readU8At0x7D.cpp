#include "types.h"
struct runtime__readU8At0x7DLayout {
    char pad0[0x7D];
    u8 unk7D;
};

extern "C" u8 runtime__readU8At0x7D(struct runtime__readU8At0x7DLayout *object) {
    return object->unk7D;
}
