#include "types.h"
struct runtime__readWordAt0x9C_006024F8Layout {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" s32 runtime__readWordAt0x9C_006024F8(struct runtime__readWordAt0x9C_006024F8Layout *object) {
    return object->unk9C;
}
