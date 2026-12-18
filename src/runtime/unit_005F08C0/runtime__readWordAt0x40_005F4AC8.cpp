#include "types.h"
struct runtime__readWordAt0x40_005F4AC8Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" s32 runtime__readWordAt0x40_005F4AC8(struct runtime__readWordAt0x40_005F4AC8Layout *object) {
    return object->unk40;
}
