#include "types.h"
struct runtime__readWordAt0x10B8Layout {
    char pad0[0x10B8];
    s32 unk10B8;
};

extern "C" s32 runtime__readWordAt0x10B8(struct runtime__readWordAt0x10B8Layout *object) {
    return object->unk10B8;
}
