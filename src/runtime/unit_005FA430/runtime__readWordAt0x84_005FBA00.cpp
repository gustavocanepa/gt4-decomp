#include "types.h"
struct runtime__readWordAt0x84_005FBA00Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" s32 runtime__readWordAt0x84_005FBA00(struct runtime__readWordAt0x84_005FBA00Layout *object) {
    return object->unk84;
}
