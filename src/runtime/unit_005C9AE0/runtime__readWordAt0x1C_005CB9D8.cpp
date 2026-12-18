#include "types.h"
struct runtime__readWordAt0x1C_005CB9D8Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" s32 runtime__readWordAt0x1C_005CB9D8(struct runtime__readWordAt0x1C_005CB9D8Layout *object) {
    return object->unk1C;
}
