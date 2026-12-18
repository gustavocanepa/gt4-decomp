#include "types.h"
struct runtime__readU8At0x7CLayout {
    char pad0[0x7C];
    u8 unk7C;
};

extern "C" u8 runtime__readU8At0x7C(struct runtime__readU8At0x7CLayout *object) {
    return object->unk7C;
}
