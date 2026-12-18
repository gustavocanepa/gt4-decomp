#include "types.h"
struct runtime__readWordAt0x5C_00601720Layout {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" s32 runtime__readWordAt0x5C_00601720(struct runtime__readWordAt0x5C_00601720Layout *object) {
    return object->unk5C;
}
