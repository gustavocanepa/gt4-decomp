#include "types.h"
struct runtime__readWordAt0x40_0060F880Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" s32 runtime__readWordAt0x40_0060F880(struct runtime__readWordAt0x40_0060F880Layout *object) {
    return object->unk40;
}
