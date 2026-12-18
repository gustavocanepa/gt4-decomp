#include "types.h"
struct runtime__readWordAt0xC_0060B9F0Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_0060B9F0(struct runtime__readWordAt0xC_0060B9F0Layout *object) {
    return object->unkC;
}
