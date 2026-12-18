#include "types.h"
struct runtime__readWordAt0x24_005CB9E8Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" s32 runtime__readWordAt0x24_005CB9E8(struct runtime__readWordAt0x24_005CB9E8Layout *object) {
    return object->unk24;
}
