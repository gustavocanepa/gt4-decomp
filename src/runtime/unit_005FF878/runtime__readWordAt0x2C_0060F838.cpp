#include "types.h"
struct runtime__readWordAt0x2C_0060F838Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" s32 runtime__readWordAt0x2C_0060F838(struct runtime__readWordAt0x2C_0060F838Layout *object) {
    return object->unk2C;
}
