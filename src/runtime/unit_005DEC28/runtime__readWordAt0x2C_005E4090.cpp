#include "types.h"
struct runtime__readWordAt0x2C_005E4090Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" s32 runtime__readWordAt0x2C_005E4090(struct runtime__readWordAt0x2C_005E4090Layout *object) {
    return object->unk2C;
}
