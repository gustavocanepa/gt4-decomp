#include "types.h"
struct runtime__readWordAt0x2C_005E8808Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" s32 runtime__readWordAt0x2C_005E8808(struct runtime__readWordAt0x2C_005E8808Layout *object) {
    return object->unk2C;
}
