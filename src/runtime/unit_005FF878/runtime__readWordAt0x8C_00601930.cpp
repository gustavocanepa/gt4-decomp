#include "types.h"
struct runtime__readWordAt0x8C_00601930Layout {
    char pad0[0x8C];
    s32 unk8C;
};

extern "C" s32 runtime__readWordAt0x8C_00601930(struct runtime__readWordAt0x8C_00601930Layout *object) {
    return object->unk8C;
}
