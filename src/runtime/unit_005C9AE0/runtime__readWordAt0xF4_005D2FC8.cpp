#include "types.h"
struct runtime__readWordAt0xF4_005D2FC8Layout {
    char pad0[0xF4];
    s32 unkF4;
};

extern "C" s32 runtime__readWordAt0xF4_005D2FC8(struct runtime__readWordAt0xF4_005D2FC8Layout *object) {
    return object->unkF4;
}
