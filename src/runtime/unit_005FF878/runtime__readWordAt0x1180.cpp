#include "types.h"
struct runtime__readWordAt0x1180Layout {
    char pad0[0x1180];
    s32 unk1180;
};

extern "C" s32 runtime__readWordAt0x1180(struct runtime__readWordAt0x1180Layout *object) {
    return object->unk1180;
}
