#include "types.h"
struct runtime__readU8At0x3CLayout {
    char pad0[0x3C];
    u8 unk3C;
};

extern "C" u8 runtime__readU8At0x3C(struct runtime__readU8At0x3CLayout *object) {
    return object->unk3C;
}
