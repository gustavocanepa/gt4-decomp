#include "types.h"
struct runtime__readWordAt0x1C8Layout {
    char pad0[0x1C8];
    s32 unk1C8;
};

extern "C" s32 runtime__readWordAt0x1C8(struct runtime__readWordAt0x1C8Layout *object) {
    return object->unk1C8;
}
