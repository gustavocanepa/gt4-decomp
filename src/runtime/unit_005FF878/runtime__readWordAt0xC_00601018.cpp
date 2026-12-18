#include "types.h"
struct runtime__readWordAt0xC_00601018Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_00601018(struct runtime__readWordAt0xC_00601018Layout *object) {
    return object->unkC;
}
