#include "types.h"
struct runtime__readWordAt0x40_005F5150Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" s32 runtime__readWordAt0x40_005F5150(struct runtime__readWordAt0x40_005F5150Layout *object) {
    return object->unk40;
}
