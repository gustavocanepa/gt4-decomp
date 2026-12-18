#include "types.h"
struct runtime__readWordAt0xC0_005C4CD0Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" s32 runtime__readWordAt0xC0_005C4CD0(struct runtime__readWordAt0xC0_005C4CD0Layout *object) {
    return object->unkC0;
}
