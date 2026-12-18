#include "types.h"
struct runtime__readWordAt0x4_005FDC18Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_005FDC18(struct runtime__readWordAt0x4_005FDC18Layout *object) {
    return object->unk4;
}
