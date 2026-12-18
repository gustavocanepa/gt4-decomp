#include "types.h"
struct runtime__readWordAt0xC_0060B1C8Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_0060B1C8(struct runtime__readWordAt0xC_0060B1C8Layout *object) {
    return object->unkC;
}
