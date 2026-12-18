#include "types.h"
struct runtime__readU8At0x5CLayout {
    char pad0[0x5C];
    u8 unk5C;
};

extern "C" u8 runtime__readU8At0x5C(struct runtime__readU8At0x5CLayout *object) {
    return object->unk5C;
}
