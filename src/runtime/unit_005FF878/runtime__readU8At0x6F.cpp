#include "types.h"
struct runtime__readU8At0x6FLayout {
    char pad0[0x6F];
    u8 unk6F;
};

extern "C" u8 runtime__readU8At0x6F(struct runtime__readU8At0x6FLayout *object) {
    return object->unk6F;
}
