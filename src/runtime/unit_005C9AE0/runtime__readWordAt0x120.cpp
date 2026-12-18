#include "types.h"
struct runtime__readWordAt0x120Layout {
    char pad0[0x120];
    s32 unk120;
};

extern "C" s32 runtime__readWordAt0x120(struct runtime__readWordAt0x120Layout *object) {
    return object->unk120;
}
