#include "types.h"
struct runtime__readWordAt0x1C_006050F8Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" s32 runtime__readWordAt0x1C_006050F8(struct runtime__readWordAt0x1C_006050F8Layout *object) {
    return object->unk1C;
}
