#include "types.h"
struct runtime__readWordAt0xC_005FAF70Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005FAF70(struct runtime__readWordAt0xC_005FAF70Layout *object) {
    return object->unkC;
}
