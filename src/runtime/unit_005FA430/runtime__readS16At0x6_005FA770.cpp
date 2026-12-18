#include "types.h"
struct runtime__readS16At0x6_005FA770Layout {
    char pad0[0x6];
    s16 unk6;
};

extern "C" s16 runtime__readS16At0x6_005FA770(struct runtime__readS16At0x6_005FA770Layout *object) {
    return object->unk6;
}
