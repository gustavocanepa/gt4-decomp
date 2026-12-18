#include "types.h"
struct runtime__readU8At0x6BLayout {
    char pad0[0x6B];
    u8 unk6B;
};

extern "C" u8 runtime__readU8At0x6B(struct runtime__readU8At0x6BLayout *object) {
    return object->unk6B;
}
