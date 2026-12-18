#include "types.h"
struct runtime__readWordAt0x6C_005F82C8Layout {
    char pad0[0x6C];
    s32 unk6C;
};

extern "C" s32 runtime__readWordAt0x6C_005F82C8(struct runtime__readWordAt0x6C_005F82C8Layout *object) {
    return object->unk6C;
}
