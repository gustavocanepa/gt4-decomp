#include "types.h"
struct runtime__readWordAt0x6E8Layout {
    char pad0[0x6E8];
    s32 unk6E8;
};

extern "C" s32 runtime__readWordAt0x6E8(struct runtime__readWordAt0x6E8Layout *object) {
    return object->unk6E8;
}
