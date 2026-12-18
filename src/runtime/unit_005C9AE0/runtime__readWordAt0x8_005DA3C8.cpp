#include "types.h"
struct runtime__readWordAt0x8_005DA3C8Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 runtime__readWordAt0x8_005DA3C8(struct runtime__readWordAt0x8_005DA3C8Layout *object) {
    return object->unk8;
}
