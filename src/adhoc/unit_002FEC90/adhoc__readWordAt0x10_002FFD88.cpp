#include "types.h"
struct adhoc__readWordAt0x10_002FFD88Layout {
    u8 pad0[0x10];
    s32 unk10;
};

extern "C" s32 adhoc__readWordAt0x10_002FFD88(struct adhoc__readWordAt0x10_002FFD88Layout *object) {
    return object->unk10;
}
