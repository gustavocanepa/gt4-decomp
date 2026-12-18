#include "types.h"
struct runtime__readWordAt0x98_006024E8Layout {
    char pad0[0x98];
    s32 unk98;
};

extern "C" s32 runtime__readWordAt0x98_006024E8(struct runtime__readWordAt0x98_006024E8Layout *object) {
    return object->unk98;
}
