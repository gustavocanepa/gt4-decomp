#include "types.h"
struct runtime__readWordAt0x1B4Layout {
    char pad0[0x1B4];
    s32 unk1B4;
};

extern "C" s32 runtime__readWordAt0x1B4(struct runtime__readWordAt0x1B4Layout *object) {
    return object->unk1B4;
}
