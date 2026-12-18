#include "types.h"
struct runtime__readWordAt0x10B0Layout {
    char pad0[0x10B0];
    s32 unk10B0;
};

extern "C" s32 runtime__readWordAt0x10B0(struct runtime__readWordAt0x10B0Layout *object) {
    return object->unk10B0;
}
