#include "types.h"
struct runtime__readWordAt0x1140Layout {
    char pad0[0x1140];
    s32 unk1140;
};

extern "C" s32 runtime__readWordAt0x1140(struct runtime__readWordAt0x1140Layout *object) {
    return object->unk1140;
}
