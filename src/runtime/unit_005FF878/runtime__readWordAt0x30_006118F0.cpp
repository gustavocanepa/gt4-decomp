#include "types.h"
struct runtime__readWordAt0x30_006118F0Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_006118F0(struct runtime__readWordAt0x30_006118F0Layout *object) {
    return object->unk30;
}
