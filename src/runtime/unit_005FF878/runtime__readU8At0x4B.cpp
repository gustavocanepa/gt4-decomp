#include "types.h"
struct runtime__readU8At0x4BLayout {
    char pad0[0x4B];
    u8 unk4B;
};

extern "C" u8 runtime__readU8At0x4B(struct runtime__readU8At0x4BLayout *object) {
    return object->unk4B;
}
