#include "types.h"
struct runtime__readWordAt0x4_00613E30Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_00613E30(struct runtime__readWordAt0x4_00613E30Layout *object) {
    return object->unk4;
}
