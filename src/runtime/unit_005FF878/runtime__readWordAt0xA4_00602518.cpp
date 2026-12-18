#include "types.h"
struct runtime__readWordAt0xA4_00602518Layout {
    char pad0[0xA4];
    s32 unkA4;
};

extern "C" s32 runtime__readWordAt0xA4_00602518(struct runtime__readWordAt0xA4_00602518Layout *object) {
    return object->unkA4;
}
