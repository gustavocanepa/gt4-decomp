#include "types.h"
struct race__readWordAt0x4Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 race__readWordAt0x4(struct race__readWordAt0x4Layout *object) {
    return object->unk4;
}
