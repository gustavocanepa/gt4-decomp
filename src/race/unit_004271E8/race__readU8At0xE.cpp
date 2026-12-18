#include "types.h"
struct race__readU8At0xELayout {
    char pad0[0xE];
    u8 unkE;
};

extern "C" u8 race__readU8At0xE(struct race__readU8At0xELayout *object) {
    return object->unkE;
}
