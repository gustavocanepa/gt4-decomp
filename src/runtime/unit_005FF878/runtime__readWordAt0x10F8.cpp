#include "types.h"
struct runtime__readWordAt0x10F8Layout {
    char pad0[0x10F8];
    s32 unk10F8;
};

extern "C" s32 runtime__readWordAt0x10F8(struct runtime__readWordAt0x10F8Layout *object) {
    return object->unk10F8;
}
