#include "types.h"
struct runtime__readU8At0x3FLayout {
    char pad0[0x3F];
    u8 unk3F;
};

extern "C" u8 runtime__readU8At0x3F(struct runtime__readU8At0x3FLayout *object) {
    return object->unk3F;
}
