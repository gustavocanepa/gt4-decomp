#include "types.h"
struct runtime__readWordAt0x108_005EA550Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" s32 runtime__readWordAt0x108_005EA550(struct runtime__readWordAt0x108_005EA550Layout *object) {
    return object->unk108;
}
