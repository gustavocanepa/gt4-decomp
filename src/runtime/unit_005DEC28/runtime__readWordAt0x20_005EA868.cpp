#include "types.h"
struct runtime__readWordAt0x20_005EA868Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" s32 runtime__readWordAt0x20_005EA868(struct runtime__readWordAt0x20_005EA868Layout *object) {
    return object->unk20;
}
