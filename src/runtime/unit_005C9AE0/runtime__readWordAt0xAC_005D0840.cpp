#include "types.h"
struct runtime__readWordAt0xAC_005D0840Layout {
    char pad0[0xAC];
    s32 unkAC;
};

extern "C" s32 runtime__readWordAt0xAC_005D0840(struct runtime__readWordAt0xAC_005D0840Layout *object) {
    return object->unkAC;
}
