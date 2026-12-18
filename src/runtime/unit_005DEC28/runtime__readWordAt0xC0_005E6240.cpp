#include "types.h"
struct runtime__readWordAt0xC0_005E6240Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" s32 runtime__readWordAt0xC0_005E6240(struct runtime__readWordAt0xC0_005E6240Layout *object) {
    return object->unkC0;
}
