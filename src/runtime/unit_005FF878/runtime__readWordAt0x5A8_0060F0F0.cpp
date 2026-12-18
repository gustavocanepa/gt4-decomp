#include "types.h"
struct runtime__readWordAt0x5A8_0060F0F0Layout {
    char pad0[0x5A8];
    s32 unk5A8;
};

extern "C" s32 runtime__readWordAt0x5A8_0060F0F0(struct runtime__readWordAt0x5A8_0060F0F0Layout *object) {
    return object->unk5A8;
}
