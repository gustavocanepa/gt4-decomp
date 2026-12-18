#include "types.h"
struct runtime__readU8At0x10_005CDEC8Layout {
    char pad0[0x10];
    u8 unk10;
};

extern "C" u8 runtime__readU8At0x10_005CDEC8(struct runtime__readU8At0x10_005CDEC8Layout *object) {
    return object->unk10;
}
