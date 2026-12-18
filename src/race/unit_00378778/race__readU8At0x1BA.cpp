#include "types.h"
struct race__readU8At0x1BALayout {
    char pad0[0x1BA];
    u8 unk1BA;
};

extern "C" u8 race__readU8At0x1BA(struct race__readU8At0x1BALayout *object) {
    return object->unk1BA;
}
