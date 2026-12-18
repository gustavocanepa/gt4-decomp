#include "types.h"
struct runtime__readWordAt0xAC_005C2148Layout {
    char pad0[0xAC];
    s32 unkAC;
};

extern "C" s32 runtime__readWordAt0xAC_005C2148(struct runtime__readWordAt0xAC_005C2148Layout *object) {
    return object->unkAC;
}
