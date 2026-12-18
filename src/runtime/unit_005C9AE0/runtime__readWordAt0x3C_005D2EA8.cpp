#include "types.h"
struct runtime__readWordAt0x3C_005D2EA8Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" s32 runtime__readWordAt0x3C_005D2EA8(struct runtime__readWordAt0x3C_005D2EA8Layout *object) {
    return object->unk3C;
}
