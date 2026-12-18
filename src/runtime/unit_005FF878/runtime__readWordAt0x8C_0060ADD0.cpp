#include "types.h"
struct runtime__readWordAt0x8C_0060ADD0Layout {
    char pad0[0x8C];
    s32 unk8C;
};

extern "C" s32 runtime__readWordAt0x8C_0060ADD0(struct runtime__readWordAt0x8C_0060ADD0Layout *object) {
    return object->unk8C;
}
