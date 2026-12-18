#include "types.h"
struct runtime__readWordAt0x10_005CE0E0Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 runtime__readWordAt0x10_005CE0E0(struct runtime__readWordAt0x10_005CE0E0Layout *object) {
    return object->unk10;
}
