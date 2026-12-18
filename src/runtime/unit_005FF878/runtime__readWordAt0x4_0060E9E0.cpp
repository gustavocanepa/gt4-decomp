#include "types.h"
struct runtime__readWordAt0x4_0060E9E0Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_0060E9E0(struct runtime__readWordAt0x4_0060E9E0Layout *object) {
    return object->unk4;
}
