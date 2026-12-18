#include "types.h"
struct runtime__readWordAt0xC_005FAC00Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005FAC00(struct runtime__readWordAt0xC_005FAC00Layout *object) {
    return object->unkC;
}
