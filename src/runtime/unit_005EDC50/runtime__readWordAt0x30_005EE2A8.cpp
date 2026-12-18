#include "types.h"
struct runtime__readWordAt0x30_005EE2A8Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_005EE2A8(struct runtime__readWordAt0x30_005EE2A8Layout *object) {
    return object->unk30;
}
