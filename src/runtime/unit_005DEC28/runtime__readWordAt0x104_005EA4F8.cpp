#include "types.h"
struct runtime__readWordAt0x104_005EA4F8Layout {
    char pad0[0x104];
    s32 unk104;
};

extern "C" s32 runtime__readWordAt0x104_005EA4F8(struct runtime__readWordAt0x104_005EA4F8Layout *object) {
    return object->unk104;
}
