#include "types.h"
struct runtime__readS16At0x4_005FA768Layout {
    char pad0[0x4];
    s16 unk4;
};

extern "C" s16 runtime__readS16At0x4_005FA768(struct runtime__readS16At0x4_005FA768Layout *object) {
    return object->unk4;
}
