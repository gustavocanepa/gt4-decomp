#include "types.h"
struct runtime__readWordAt0x284Layout {
    char pad0[0x284];
    s32 unk284;
};

extern "C" s32 runtime__readWordAt0x284(struct runtime__readWordAt0x284Layout *object) {
    return object->unk284;
}
