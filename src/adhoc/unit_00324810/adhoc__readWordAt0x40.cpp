#include "types.h"
struct adhoc__readWordAt0x40Layout {
    u8 pad0[0x40];
    s32 unk40;
};

extern "C" s32 adhoc__readWordAt0x40(struct adhoc__readWordAt0x40Layout *object) {
    return object->unk40;
}
