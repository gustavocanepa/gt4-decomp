#include "types.h"
struct runtime__readWordAt0x4F8Layout {
    char pad0[0x4F8];
    s32 unk4F8;
};

extern "C" s32 runtime__readWordAt0x4F8(struct runtime__readWordAt0x4F8Layout *object) {
    return object->unk4F8;
}
