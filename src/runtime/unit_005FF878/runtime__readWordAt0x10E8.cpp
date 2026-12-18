#include "types.h"
struct runtime__readWordAt0x10E8Layout {
    char pad0[0x10E8];
    s32 unk10E8;
};

extern "C" s32 runtime__readWordAt0x10E8(struct runtime__readWordAt0x10E8Layout *object) {
    return object->unk10E8;
}
