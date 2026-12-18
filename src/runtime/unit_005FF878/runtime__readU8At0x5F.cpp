#include "types.h"
struct runtime__readU8At0x5FLayout {
    char pad0[0x5F];
    u8 unk5F;
};

extern "C" u8 runtime__readU8At0x5F(struct runtime__readU8At0x5FLayout *object) {
    return object->unk5F;
}
