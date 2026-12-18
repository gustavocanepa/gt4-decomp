#include "types.h"
struct runtime__readU8At0x6CLayout {
    char pad0[0x6C];
    u8 unk6C;
};

extern "C" u8 runtime__readU8At0x6C(struct runtime__readU8At0x6CLayout *object) {
    return object->unk6C;
}
