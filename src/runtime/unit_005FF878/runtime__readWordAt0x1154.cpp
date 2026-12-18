#include "types.h"
struct runtime__readWordAt0x1154Layout {
    char pad0[0x1154];
    s32 unk1154;
};

extern "C" s32 runtime__readWordAt0x1154(struct runtime__readWordAt0x1154Layout *object) {
    return object->unk1154;
}
