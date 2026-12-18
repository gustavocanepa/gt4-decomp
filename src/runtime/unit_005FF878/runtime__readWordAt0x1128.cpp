#include "types.h"
struct runtime__readWordAt0x1128Layout {
    char pad0[0x1128];
    s32 unk1128;
};

extern "C" s32 runtime__readWordAt0x1128(struct runtime__readWordAt0x1128Layout *object) {
    return object->unk1128;
}
