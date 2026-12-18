#include "types.h"
struct runtime__readWordAt0x1F8Layout {
    char pad0[0x1F8];
    s32 unk1F8;
};

extern "C" s32 runtime__readWordAt0x1F8(struct runtime__readWordAt0x1F8Layout *object) {
    return object->unk1F8;
}
