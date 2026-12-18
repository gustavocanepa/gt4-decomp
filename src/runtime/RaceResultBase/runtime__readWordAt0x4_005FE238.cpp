#include "types.h"
struct runtime__readWordAt0x4_005FE238Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_005FE238(struct runtime__readWordAt0x4_005FE238Layout *object) {
    return object->unk4;
}
