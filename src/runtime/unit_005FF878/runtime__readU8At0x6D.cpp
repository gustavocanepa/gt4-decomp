#include "types.h"
struct runtime__readU8At0x6DLayout {
    char pad0[0x6D];
    u8 unk6D;
};

extern "C" u8 runtime__readU8At0x6D(struct runtime__readU8At0x6DLayout *object) {
    return object->unk6D;
}
