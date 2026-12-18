#include "types.h"
struct runtime__readWordAt0x1C4Layout {
    char pad0[0x1C4];
    s32 unk1C4;
};

extern "C" s32 runtime__readWordAt0x1C4(struct runtime__readWordAt0x1C4Layout *object) {
    return object->unk1C4;
}
