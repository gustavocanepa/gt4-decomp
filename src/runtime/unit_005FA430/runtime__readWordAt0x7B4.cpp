#include "types.h"
struct runtime__readWordAt0x7B4Layout {
    char pad0[0x7B4];
    s32 unk7B4;
};

extern "C" s32 runtime__readWordAt0x7B4(struct runtime__readWordAt0x7B4Layout *object) {
    return object->unk7B4;
}
