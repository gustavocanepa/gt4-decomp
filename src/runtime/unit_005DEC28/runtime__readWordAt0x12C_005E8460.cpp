#include "types.h"
struct runtime__readWordAt0x12C_005E8460Layout {
    char pad0[0x12C];
    s32 unk12C;
};

extern "C" s32 runtime__readWordAt0x12C_005E8460(struct runtime__readWordAt0x12C_005E8460Layout *object) {
    return object->unk12C;
}
