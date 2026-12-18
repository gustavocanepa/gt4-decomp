#include "types.h"
struct runtime__readWordAt0xC_005F7C88Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005F7C88(struct runtime__readWordAt0xC_005F7C88Layout *object) {
    return object->unkC;
}
