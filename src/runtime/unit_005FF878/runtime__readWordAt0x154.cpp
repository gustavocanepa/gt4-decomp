#include "types.h"
struct runtime__readWordAt0x154Layout {
    char pad0[0x154];
    s32 unk154;
};

extern "C" s32 runtime__readWordAt0x154(struct runtime__readWordAt0x154Layout *object) {
    return object->unk154;
}
