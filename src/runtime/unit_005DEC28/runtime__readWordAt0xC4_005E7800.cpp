#include "types.h"
struct runtime__readWordAt0xC4_005E7800Layout {
    char pad0[0xC4];
    s32 unkC4;
};

extern "C" s32 runtime__readWordAt0xC4_005E7800(struct runtime__readWordAt0xC4_005E7800Layout *object) {
    return object->unkC4;
}
