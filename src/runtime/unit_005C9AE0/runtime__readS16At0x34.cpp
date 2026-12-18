#include "types.h"
struct runtime__readS16At0x34Layout {
    char pad0[0x34];
    s16 unk34;
};

extern "C" s16 runtime__readS16At0x34(struct runtime__readS16At0x34Layout *object) {
    return object->unk34;
}
