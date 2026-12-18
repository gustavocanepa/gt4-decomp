#include "types.h"
struct runtime__readWordAt0x12C_005CD6C8Layout {
    char pad0[0x12C];
    s32 unk12C;
};

extern "C" s32 runtime__readWordAt0x12C_005CD6C8(struct runtime__readWordAt0x12C_005CD6C8Layout *object) {
    return object->unk12C;
}
