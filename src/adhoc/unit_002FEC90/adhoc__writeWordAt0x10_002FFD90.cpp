#include "types.h"
struct adhoc__writeWordAt0x10_002FFD90Layout {
    u8 pad0[0x10];
    s32 unk10;
};

extern "C" void adhoc__writeWordAt0x10_002FFD90(struct adhoc__writeWordAt0x10_002FFD90Layout *object, s32 value) {
    object->unk10 = value;
}
