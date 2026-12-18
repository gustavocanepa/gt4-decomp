#include "types.h"
struct runtime__readWordAt0x54_00612468Layout {
    char pad0[0x54];
    s32 unk54;
};

extern "C" s32 runtime__readWordAt0x54_00612468(struct runtime__readWordAt0x54_00612468Layout *object) {
    return object->unk54;
}
