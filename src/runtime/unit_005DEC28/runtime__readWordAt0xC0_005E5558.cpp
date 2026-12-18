#include "types.h"
struct runtime__readWordAt0xC0_005E5558Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" s32 runtime__readWordAt0xC0_005E5558(struct runtime__readWordAt0xC0_005E5558Layout *object) {
    return object->unkC0;
}
