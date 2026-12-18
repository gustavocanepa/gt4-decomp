#include "types.h"
struct runtime__readWordAt0x3C_0060F870Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" s32 runtime__readWordAt0x3C_0060F870(struct runtime__readWordAt0x3C_0060F870Layout *object) {
    return object->unk3C;
}
