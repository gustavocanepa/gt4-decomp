#include "types.h"
struct runtime__readWordAt0x4_00604E60Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_00604E60(struct runtime__readWordAt0x4_00604E60Layout *object) {
    return object->unk4;
}
