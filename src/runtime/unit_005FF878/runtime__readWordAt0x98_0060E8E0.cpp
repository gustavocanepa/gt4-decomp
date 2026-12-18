#include "types.h"
struct runtime__readWordAt0x98_0060E8E0Layout {
    char pad0[0x98];
    s32 unk98;
};

extern "C" s32 runtime__readWordAt0x98_0060E8E0(struct runtime__readWordAt0x98_0060E8E0Layout *object) {
    return object->unk98;
}
