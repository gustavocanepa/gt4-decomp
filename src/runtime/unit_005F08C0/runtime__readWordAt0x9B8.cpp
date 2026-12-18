#include "types.h"
struct runtime__readWordAt0x9B8Layout {
    char pad0[0x9B8];
    s32 unk9B8;
};

extern "C" s32 runtime__readWordAt0x9B8(struct runtime__readWordAt0x9B8Layout *object) {
    return object->unk9B8;
}
