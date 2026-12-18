#include "types.h"
struct runtime__readWordAt0x108_005DA7F0Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" s32 runtime__readWordAt0x108_005DA7F0(struct runtime__readWordAt0x108_005DA7F0Layout *object) {
    return object->unk108;
}
