#include "types.h"
struct runtime__readU8At0x16BLayout {
    char pad0[0x16B];
    u8 unk16B;
};

extern "C" u8 runtime__readU8At0x16B(struct runtime__readU8At0x16BLayout *object) {
    return object->unk16B;
}
