#include "types.h"
struct runtime__readWordAt0x14_00601610Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" s32 runtime__readWordAt0x14_00601610(struct runtime__readWordAt0x14_00601610Layout *object) {
    return object->unk14;
}
