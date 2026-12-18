#include "types.h"
struct runtime__readWordAt0xC_005F7EC8Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005F7EC8(struct runtime__readWordAt0xC_005F7EC8Layout *object) {
    return object->unkC;
}
