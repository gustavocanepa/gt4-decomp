#include "types.h"
struct runtime__readWordAt0xC_006050F0Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_006050F0(struct runtime__readWordAt0xC_006050F0Layout *object) {
    return object->unkC;
}
