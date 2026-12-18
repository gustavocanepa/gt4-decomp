#include "types.h"
struct runtime__readWordAt0x4_00612600Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_00612600(struct runtime__readWordAt0x4_00612600Layout *object) {
    return object->unk4;
}
