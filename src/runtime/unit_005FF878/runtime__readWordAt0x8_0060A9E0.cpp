#include "types.h"
struct runtime__readWordAt0x8_0060A9E0Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 runtime__readWordAt0x8_0060A9E0(struct runtime__readWordAt0x8_0060A9E0Layout *object) {
    return object->unk8;
}
