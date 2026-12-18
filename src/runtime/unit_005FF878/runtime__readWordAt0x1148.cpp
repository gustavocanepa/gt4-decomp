#include "types.h"
struct runtime__readWordAt0x1148Layout {
    char pad0[0x1148];
    s32 unk1148;
};

extern "C" s32 runtime__readWordAt0x1148(struct runtime__readWordAt0x1148Layout *object) {
    return object->unk1148;
}
