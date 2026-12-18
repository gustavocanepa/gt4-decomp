#include "types.h"
struct runtime__readU8At0x4CLayout {
    char pad0[0x4C];
    u8 unk4C;
};

extern "C" u8 runtime__readU8At0x4C(struct runtime__readU8At0x4CLayout *object) {
    return object->unk4C;
}
