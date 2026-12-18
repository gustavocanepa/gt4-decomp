#include "types.h"
struct runtime__readWordAt0xC_00605438Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_00605438(struct runtime__readWordAt0xC_00605438Layout *object) {
    return object->unkC;
}
