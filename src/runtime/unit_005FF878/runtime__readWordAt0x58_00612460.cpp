#include "types.h"
struct runtime__readWordAt0x58_00612460Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" s32 runtime__readWordAt0x58_00612460(struct runtime__readWordAt0x58_00612460Layout *object) {
    return object->unk58;
}
