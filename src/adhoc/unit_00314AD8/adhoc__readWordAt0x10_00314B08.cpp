#include "types.h"
struct adhoc__readWordAt0x10_00314B08Layout {
    u8 pad0[0x10];
    s32 unk10;
};

extern "C" s32 adhoc__readWordAt0x10_00314B08(struct adhoc__readWordAt0x10_00314B08Layout *object) {
    return object->unk10;
}
