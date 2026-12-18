#include "types.h"
struct runtime__readWordAt0x10D8Layout {
    char pad0[0x10D8];
    s32 unk10D8;
};

extern "C" s32 runtime__readWordAt0x10D8(struct runtime__readWordAt0x10D8Layout *object) {
    return object->unk10D8;
}
