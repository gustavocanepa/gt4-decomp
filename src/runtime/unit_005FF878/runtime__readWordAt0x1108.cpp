#include "types.h"
struct runtime__readWordAt0x1108Layout {
    char pad0[0x1108];
    s32 unk1108;
};

extern "C" s32 runtime__readWordAt0x1108(struct runtime__readWordAt0x1108Layout *object) {
    return object->unk1108;
}
