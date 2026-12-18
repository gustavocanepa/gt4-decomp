#include "types.h"
struct runtime__readWordAt0xC_00600E78Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_00600E78(struct runtime__readWordAt0xC_00600E78Layout *object) {
    return object->unkC;
}
