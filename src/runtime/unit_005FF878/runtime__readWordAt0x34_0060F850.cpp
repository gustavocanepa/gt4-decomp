#include "types.h"
struct runtime__readWordAt0x34_0060F850Layout {
    char pad0[0x34];
    s32 unk34;
};

extern "C" s32 runtime__readWordAt0x34_0060F850(struct runtime__readWordAt0x34_0060F850Layout *object) {
    return object->unk34;
}
