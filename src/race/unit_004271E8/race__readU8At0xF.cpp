#include "types.h"
struct race__readU8At0xFLayout {
    char pad0[0xF];
    u8 unkF;
};

extern "C" u8 race__readU8At0xF(struct race__readU8At0xFLayout *object) {
    return object->unkF;
}
