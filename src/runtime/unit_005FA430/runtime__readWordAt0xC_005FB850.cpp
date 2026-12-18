#include "types.h"
struct runtime__readWordAt0xC_005FB850Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005FB850(struct runtime__readWordAt0xC_005FB850Layout *object) {
    return object->unkC;
}
