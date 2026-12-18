#include "types.h"
struct runtime__readU8At0x7FLayout {
    char pad0[0x7F];
    u8 unk7F;
};

extern "C" u8 runtime__readU8At0x7F(struct runtime__readU8At0x7FLayout *object) {
    return object->unk7F;
}
