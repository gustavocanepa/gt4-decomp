#include "types.h"
struct runtime__readWordAt0x28_005E4080Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" s32 runtime__readWordAt0x28_005E4080(struct runtime__readWordAt0x28_005E4080Layout *object) {
    return object->unk28;
}
