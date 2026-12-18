#include "types.h"
struct runtime__readWordAt0x144Layout {
    char pad0[0x144];
    s32 unk144;
};

extern "C" s32 runtime__readWordAt0x144(struct runtime__readWordAt0x144Layout *object) {
    return object->unk144;
}
