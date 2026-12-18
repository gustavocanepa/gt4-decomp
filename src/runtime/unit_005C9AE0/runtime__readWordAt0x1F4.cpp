#include "types.h"
struct runtime__readWordAt0x1F4Layout {
    char pad0[0x1F4];
    s32 unk1F4;
};

extern "C" s32 runtime__readWordAt0x1F4(struct runtime__readWordAt0x1F4Layout *object) {
    return object->unk1F4;
}
