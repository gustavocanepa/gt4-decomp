#include "types.h"
struct runtime__readWordAt0x54_005E8DA8Layout {
    char pad0[0x54];
    s32 unk54;
};

extern "C" s32 runtime__readWordAt0x54_005E8DA8(struct runtime__readWordAt0x54_005E8DA8Layout *object) {
    return object->unk54;
}
