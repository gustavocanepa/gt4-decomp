#include "types.h"
struct runtime__readWordAt0xAC_00602538Layout {
    char pad0[0xAC];
    s32 unkAC;
};

extern "C" s32 runtime__readWordAt0xAC_00602538(struct runtime__readWordAt0xAC_00602538Layout *object) {
    return object->unkAC;
}
