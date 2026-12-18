#include "types.h"
struct runtime__readU8At0x8BLayout {
    char pad0[0x8B];
    u8 unk8B;
};

extern "C" u8 runtime__readU8At0x8B(struct runtime__readU8At0x8BLayout *object) {
    return object->unk8B;
}
