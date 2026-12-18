#include "types.h"
struct runtime__readWordAt0xA4_0060AFC8Layout {
    char pad0[0xA4];
    s32 unkA4;
};

extern "C" s32 runtime__readWordAt0xA4_0060AFC8(struct runtime__readWordAt0xA4_0060AFC8Layout *object) {
    return object->unkA4;
}
