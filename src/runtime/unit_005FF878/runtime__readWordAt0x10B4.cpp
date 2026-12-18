#include "types.h"
struct runtime__readWordAt0x10B4Layout {
    char pad0[0x10B4];
    s32 unk10B4;
};

extern "C" s32 runtime__readWordAt0x10B4(struct runtime__readWordAt0x10B4Layout *object) {
    return object->unk10B4;
}
