#include "types.h"
struct runtime__readWordAt0x4_0060B1C0Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_0060B1C0(struct runtime__readWordAt0x4_0060B1C0Layout *object) {
    return object->unk4;
}
