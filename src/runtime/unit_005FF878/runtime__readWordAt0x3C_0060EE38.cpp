#include "types.h"
struct runtime__readWordAt0x3C_0060EE38Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" s32 runtime__readWordAt0x3C_0060EE38(struct runtime__readWordAt0x3C_0060EE38Layout *object) {
    return object->unk3C;
}
