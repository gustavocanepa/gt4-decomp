#include "types.h"
struct runtime__readU8At0x16CLayout {
    char pad0[0x16C];
    u8 unk16C;
};

extern "C" u8 runtime__readU8At0x16C(struct runtime__readU8At0x16CLayout *object) {
    return object->unk16C;
}
