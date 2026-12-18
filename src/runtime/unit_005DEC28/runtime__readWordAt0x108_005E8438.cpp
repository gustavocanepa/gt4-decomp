#include "types.h"
struct runtime__readWordAt0x108_005E8438Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" s32 runtime__readWordAt0x108_005E8438(struct runtime__readWordAt0x108_005E8438Layout *object) {
    return object->unk108;
}
