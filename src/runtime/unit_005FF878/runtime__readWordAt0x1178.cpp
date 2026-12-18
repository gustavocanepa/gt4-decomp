#include "types.h"
struct runtime__readWordAt0x1178Layout {
    char pad0[0x1178];
    s32 unk1178;
};

extern "C" s32 runtime__readWordAt0x1178(struct runtime__readWordAt0x1178Layout *object) {
    return object->unk1178;
}
