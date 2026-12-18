#include "types.h"
struct runtime__readWordAt0x10C8Layout {
    char pad0[0x10C8];
    s32 unk10C8;
};

extern "C" s32 runtime__readWordAt0x10C8(struct runtime__readWordAt0x10C8Layout *object) {
    return object->unk10C8;
}
