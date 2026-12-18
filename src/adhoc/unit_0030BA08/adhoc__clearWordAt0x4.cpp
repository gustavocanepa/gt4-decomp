#include "types.h"
struct adhoc__clearWordAt0x4Layout {
    u8 pad0[0x4];
    s32 unk4;
};

extern "C" void adhoc__clearWordAt0x4(struct adhoc__clearWordAt0x4Layout *object) {
    object->unk4 = 0;
}
