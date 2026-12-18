#include "types.h"
struct runtime__readWordAt0x140Layout {
    char pad0[0x140];
    s32 unk140;
};

extern "C" s32 runtime__readWordAt0x140(struct runtime__readWordAt0x140Layout *object) {
    return object->unk140;
}
