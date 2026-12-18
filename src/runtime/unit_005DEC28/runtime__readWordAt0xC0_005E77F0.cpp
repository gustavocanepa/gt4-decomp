#include "types.h"
struct runtime__readWordAt0xC0_005E77F0Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" s32 runtime__readWordAt0xC0_005E77F0(struct runtime__readWordAt0xC0_005E77F0Layout *object) {
    return object->unkC0;
}
